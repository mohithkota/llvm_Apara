//===-- APARAImage.cpp - APARA image layout, branch islands, code labels ---===//
// llvm_frontend_complier B2-B4 (2026-11-18). The back-end TAIL that compiler/ ran in Python after packing, ported
// into llc so the LLVM path needs no Python back end (with -apara-packetize -apara-image):
//   B2 bundle sizes + alignment: mcode_align's rule (capacity 8 for a bundle holding a control transfer / load /
//      store / divide / sqrt, else the count rounded up to 1/2/4/8; each bundle at the next multiple of its
//      capacity, the gap filled by power-of-two pad bundles) -- align_cost.layout; duplicate labels merged
//      (bundler._merge_duplicate_labels); align-aware widening, policy `auto` (bundler._align_aware_widen R20.22:
//      every sub-capacity bundle padded to 8 with $null, loop bundles only if the image would not fit IMEM);
//   B3 branch reach: a BRANCH holds a 12-bit word displacement [-2048, 2047]; an out-of-range `$goto` gets an island
//      bundle within reach (far_branches.relax: after a bundle execution cannot fall out of, else with a skip jump,
//      fewest enclosing loops first);
//   B4 code labels: `$set rd 0 <function>` -> the label's word address, `$set rd 0 __icall_K` -> the address of the
//      next register-indirect `$call` (bundler.resolve_code_labels).
// Same algorithms, same tie-breaks, so the image is byte-identical to the Python tail's (checked on every run with
// -apara-mcode-pretail + llvm_frontend/t1/backend_tail.py). LLVM's generic BranchRelaxation cannot be used as is:
// a bundle's size depends on its alignment (capacity rule), which per-instruction sizes do not express.
//===----------------------------------------------------------------------===//
#include "APARAImage.h"
#include "APARAFacts.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/Support/Regex.h"
#include "llvm/Support/raw_ostream.h"
#include <algorithm>
#include <map>
#include <set>

using namespace llvm;

namespace {
constexpr int IssueWidth = APARAFacts::IssueWidth, ImemWords = APARAFacts::ImemWords, JumpMin = APARAFacts::JumpMin,
              JumpMax = APARAFacts::JumpMax, MaxIslands = 400;

struct Bundle {
  std::vector<std::string> Labels, Ins;
};
struct Slot {                        // align_cost.layout entry for a real bundle
  int Cap, Addr;
};

std::string trim(const std::string &S) { return StringRef(S).trim().str(); }
std::string norm(const std::string &S) {            // ' '.join(s.split())
  SmallVector<StringRef, 8> W;
  StringRef(S).split(W, ' ', -1, false);
  std::string R;
  for (StringRef X : W) {
    X = X.trim();
    if (X.empty())
      continue;
    if (!R.empty())
      R += ' ';
    R += X.str();
  }
  return R;
}
bool startsWith(const std::string &S, const char *P) { return StringRef(S).starts_with(P); }

bool forcesFull(const std::string &T) {             // bundler._forces_full_bundle
  for (const char *P : {"$ld", "$st", "$call", "$return", "$goto", "?", "$fsqrt", "/"})
    if (startsWith(T, P))
      return true;
  static Regex VDiv("^\\$v[[:space:]]*/");
  return VDiv.match(T);
}
int capacity(const std::vector<std::string> &Ins) {
  for (auto &T : Ins)
    if (forcesFull(T))
      return 8;
  int N = Ins.size();
  for (int C : {1, 2, 4, 8})
    if (N <= C)
      return C;
  return 8;
}
// align_cost.layout for the real bundles (pads only move the address); returns the final address = image words
int layout(const std::vector<Bundle> &B, std::vector<Slot> *Out) {
  int A = 0;
  if (Out)
    Out->clear();
  for (auto &X : B) {
    int C = capacity(X.Ins);
    while (A % C) {
      int Gap = C - A % C, P = A & -A;
      while (P > Gap)
        P /= 2;
      A += P;
    }
    if (Out)
      Out->push_back({C, A});
    A += C;
  }
  return A;
}
int imageWordsNonEmpty(const std::vector<Bundle> &B) {   // bundler._image_words (skips empty bundles)
  int A = 0;
  for (auto &X : B) {
    if (X.Ins.empty())
      continue;
    int C = capacity(X.Ins);
    while (A % C) {
      int Gap = C - A % C, P = A & -A;
      while (P > Gap)
        P /= 2;
      A += P;
    }
    A += C;
  }
  return A;
}

bool gotoTarget(const std::string &Ins, std::string &L, bool Anchored) {
  static Regex End("\\$goto[[:space:]]+([^[:space:]]+)[[:space:]]*$");
  static Regex Any("\\$goto[[:space:]]+([^[:space:]]+)");
  SmallVector<StringRef, 2> M;
  if (!(Anchored ? End : Any).match(Ins, &M))
    return false;
  L = M[1].str();
  return true;
}

std::vector<Bundle> parse(const std::string &Text, std::vector<std::string> &Header) {
  std::vector<Bundle> Out;
  std::vector<std::string> Pending, Cur;
  bool Open = false, Seen = false;
  SmallVector<StringRef, 0> Lines;
  StringRef(Text).split(Lines, '\n');
  for (StringRef LR : Lines) {
    std::string Line = LR.str(), S = trim(Line);
    if (!Seen && (S.empty() || startsWith(S, "//"))) {
      Header.push_back(Line);
      continue;
    }
    if (S.empty() || startsWith(S, "//"))
      continue;
    Seen = true;
    if (S == "||") {
      Open = true;
      Cur.clear();
    } else if (S == ";") {
      if (Open && (!Cur.empty() || !Pending.empty())) {
        Out.push_back({Pending, Cur.empty() ? std::vector<std::string>{"$null"} : Cur});
        Pending.clear();
      }
      Open = false;
    } else if (!Open && S.back() == ':') {
      Pending.push_back(S.substr(0, S.size() - 1));
    } else if (Open) {
      static Regex Ob("[[:space:]]*;ob=[0-9]+[[:space:]]*$");   // bundler._split_mem_obj
      SmallVector<StringRef, 1> M;
      if (Ob.match(S, &M))
        S = StringRef(S).substr(0, StringRef(S).size() - M[0].size()).rtrim().str();
      Cur.push_back(S);
    }
  }
  return Out;
}

void mergeLabels(std::vector<Bundle> &B) {          // bundler._merge_duplicate_labels
  std::map<std::string, std::string> Ren;
  for (auto &X : B)
    if (X.Labels.size() > 1) {
      for (size_t K = 1; K < X.Labels.size(); ++K)
        Ren[X.Labels[K]] = X.Labels[0];
      X.Labels.resize(1);
    }
  if (Ren.empty())
    return;
  static Regex R("(\\$goto|\\$call)([[:space:]]+)([A-Za-z0-9_]+)");
  for (auto &X : B)
    for (auto &T : X.Ins) {
      std::string Out, Rest = T;
      SmallVector<StringRef, 4> M;
      while (R.match(Rest, &M)) {
        size_t At = M[0].data() - Rest.data();
        auto It = Ren.find(M[3].str());
        Out += Rest.substr(0, At) + M[1].str() + M[2].str() + (It == Ren.end() ? M[3].str() : It->second);
        Rest = Rest.substr(At + M[0].size());
      }
      T = Out + Rest;
    }
}

std::vector<int> loopDepth(const std::vector<Bundle> &B) {    // bundler._loop_depth
  std::map<std::string, int> At;
  for (size_t I = 0; I < B.size(); ++I)
    for (auto &L : B[I].Labels)
      At.emplace(L, I);
  std::vector<int> D(B.size(), 0);
  for (size_t I = 0; I < B.size(); ++I)
    for (auto &T : B[I].Ins) {
      std::string L;
      if (gotoTarget(T, L, false)) {
        auto It = At.find(L);
        if (It != At.end() && It->second <= int(I))
          for (size_t K = It->second; K <= I; ++K)
            ++D[K];
      }
    }
  return D;
}

// bundler._align_aware_widen policy auto, with the size-mode rule of the old tree (bundler._size_mode_widen,
// code_size.py, IMEM_FIT.md 2026-11-03; R1 2026-11-20): loop bundles of depth >= d are widened for the smallest d
// whose image fits IMEM (deepest loops kept last); with d = 1 the straight-line bundles are also widened when that
// still fits. With d = 1 this is exactly `auto`, so every image that fits with all loops widened is unchanged; an
// image that would not fit drops the widening of its outer loops first (a $null costs the same words as a pad, so
// widening only adds words) and may then fit without the IMEM guard recompiling at a smaller code-size level.
// NO-GO as default (2026-11-20, forced overflow, unroll threshold 1024): images fit at lower guard levels but the
// un-widened loop bundles run their alignment pads every iteration -- ts192 x1.009 (9 slower / 2 faster), acc22
// x1.017, PolyBench x1.004; the guard's reduced unrolling with padded loops is faster. Opt-in: -apara-size-mode-widen.
static cl::opt<bool> SizeModeWiden("apara-size-mode-widen", cl::init(false),
    cl::desc("APARA R1: when the auto-widened image does not fit IMEM, widen only the deepest loops that fit"));
void widen(std::vector<Bundle> &B) {
  auto D = loopDepth(B);
  auto Eligible = [](const Bundle &X) { return !X.Ins.empty() && capacity(X.Ins) < IssueWidth; };
  auto Widen = [](Bundle &X) { X.Ins.resize(IssueWidth, "$null"); };
  if (!SizeModeWiden) {                               // policy auto (bundler._align_aware_widen R20.22)
    for (size_t I = 0; I < B.size(); ++I)
      if (D[I] >= 1 && Eligible(B[I]))
        Widen(B[I]);
    std::vector<std::pair<size_t, std::vector<std::string>>> Extra;
    for (size_t I = 0; I < B.size(); ++I)
      if (Eligible(B[I]))
        Extra.push_back({I, B[I].Ins});
    for (auto &E : Extra)
      Widen(B[E.first]);
    if (imageWordsNonEmpty(B) > ImemWords)
      for (auto &E : Extra)
        B[E.first].Ins = E.second;
    return;
  }
  std::vector<std::vector<std::string>> Orig;
  for (auto &X : B)
    Orig.push_back(X.Ins);
  int MaxD = 0;
  for (int X : D)
    MaxD = std::max(MaxD, X);
  for (int Min = 1; Min <= MaxD; ++Min) {
    for (size_t I = 0; I < B.size(); ++I)
      if (D[I] >= Min && Eligible(B[I]))
        Widen(B[I]);
    if (imageWordsNonEmpty(B) <= ImemWords) {
      if (Min == 1) {
        std::vector<std::pair<size_t, std::vector<std::string>>> Extra;
        for (size_t I = 0; I < B.size(); ++I)
          if (Eligible(B[I]))
            Extra.push_back({I, B[I].Ins});
        for (auto &E : Extra)
          Widen(B[E.first]);
        if (imageWordsNonEmpty(B) > ImemWords)
          for (auto &E : Extra)
            B[E.first].Ins = E.second;
      }
      return;
    }
    for (size_t I = 0; I < B.size(); ++I)
      B[I].Ins = Orig[I];
  }
  // MaxD == 0 (no loops): `auto` widens the straight-line bundles when the image still fits
  if (MaxD == 0) {
    std::vector<std::pair<size_t, std::vector<std::string>>> Extra;
    for (size_t I = 0; I < B.size(); ++I)
      if (Eligible(B[I]))
        Extra.push_back({I, B[I].Ins});
    for (auto &E : Extra)
      Widen(B[E.first]);
    if (imageWordsNonEmpty(B) > ImemWords)
      for (auto &E : Extra)
        B[E.first].Ins = E.second;
  }
}

struct Far {
  std::string Label;
  int At, To, Delta;
};
std::vector<Far> violations(const std::vector<Bundle> &B) {   // align_cost.branch_range_violations
  std::vector<Slot> S;
  layout(B, &S);
  std::map<std::string, int> Addr;
  for (size_t I = 0; I < B.size(); ++I)
    for (auto &L : B[I].Labels)
      Addr[L] = S[I].Addr;                              // last wins, as the dict assignment
  std::vector<Far> Out;
  for (size_t I = 0; I < B.size(); ++I)
    for (auto &T : B[I].Ins) {
      std::string L;
      if (gotoTarget(norm(T), L, true)) {
        auto It = Addr.find(L);
        if (It != Addr.end()) {
          int D = It->second - S[I].Addr;
          if (D < JumpMin || D > JumpMax)
            Out.push_back({L, S[I].Addr, It->second, D});
        }
      }
    }
  return Out;
}

bool relax(std::vector<Bundle> &B) {                  // far_branches.relax; false = left unchanged
  std::vector<Bundle> Orig = B;
  static Regex Uncond("^(\\? \\(\\$i64\\) \\$r0 == \\$goto [^[:space:]]+|\\$return|\\$halt)$");
  for (int N = 0;; ++N) {
    auto F = violations(B);
    if (F.empty())
      return true;
    if (N >= MaxIslands) {
      B = Orig;
      return false;
    }
    std::string Lbl = F[0].Label;
    int At = F[0].At, D = F[0].Delta;
    std::vector<Slot> S;
    layout(B, &S);
    int K = -1;
    for (size_t I = 0; I < S.size(); ++I)
      if (S[I].Addr == At) {
        K = I;
        break;
      }
    if (K < 0) {
      B = Orig;
      return false;
    }
    std::map<std::string, int> First;
    for (size_t I = 0; I < B.size(); ++I)
      for (auto &L : B[I].Labels)
        First.emplace(L, I);
    std::vector<std::pair<int, int>> Backs;
    for (size_t I = 0; I < B.size(); ++I)
      for (auto &T : B[I].Ins) {
        std::string L;
        if (gotoTarget(norm(T), L, true)) {
          auto It = First.find(L);
          if (It != First.end() && It->second <= int(I))
            Backs.push_back({It->second, I});
        }
      }
    auto Depth = [&](int I) {
      int C = 0;
      for (auto &P : Backs)
        C += P.first <= I && I < P.second;
      return C;
    };
    int Lo, Hi;
    if (D > 0) {
      Lo = At;
      Hi = At + JumpMax - 32;
    } else {
      Lo = At + JumpMin + 32;
      Hi = At;
    }
    std::vector<int> Free, Other;
    for (int I = 0; I + 1 < int(S.size()); ++I) {
      int After = S[I + 1].Addr;
      if (!(Lo < After && After < Hi) || I == K)
        continue;
      bool U = false;
      for (auto &T : B[I].Ins)
        U |= Uncond.match(norm(T));
      (U ? Free : Other).push_back(I);
    }
    auto Dist = [&](int I) { return std::abs(S[I].Addr - At); };
    std::string Name = "island_" + std::to_string(N);
    int J;
    std::vector<Bundle> Ins;
    std::string SkipLabel;
    if (!Free.empty()) {
      J = Free[0];
      for (int I : Free)
        if (Dist(I) > Dist(J))
          J = I;
      Ins.push_back({{Name}, {"? ($i64) $r0 == $goto " + Lbl}});
    } else if (!Other.empty()) {
      J = Other[0];
      for (int I : Other)
        if (std::make_pair(-Depth(I), Dist(I)) > std::make_pair(-Depth(J), Dist(J)))
          J = I;
      Ins.push_back({{}, {"? ($i64) $r0 == $goto " + Name + "_skip"}});
      Ins.push_back({{Name}, {"? ($i64) $r0 == $goto " + Lbl}});
      SkipLabel = Name + "_skip";
    } else {
      B = Orig;
      return false;
    }
    int Hit = -1, NHit = 0;
    for (size_t Q = 0; Q < B[K].Ins.size(); ++Q) {
      std::string L;
      if (gotoTarget(trim(B[K].Ins[Q]), L, true) && L == Lbl) {
        Hit = Q;
        ++NHit;
      }
    }
    if (NHit != 1) {
      B = Orig;
      return false;
    }
    std::string &T = B[K].Ins[Hit];
    size_t P = T.find("$goto " + Lbl);
    T.replace(P, 6 + Lbl.size(), "$goto " + Name);
    if (!SkipLabel.empty())
      B[J + 1].Labels.insert(B[J + 1].Labels.begin(), SkipLabel);
    B.insert(B.begin() + J + 1, Ins.begin(), Ins.end());
  }
}

static cl::opt<bool> LabelOverflowSoft("apara-label-overflow-soft", cl::init(true),
    cl::desc("APARA: a $set code label past 0xFFFF is left unresolved (soft; the IMEM fit check reports it) "
             "instead of a fatal error (HIL Phase A1)"));
bool resolveLabels(std::vector<Bundle> &B, std::string &Err) {   // bundler.resolve_code_labels
  std::vector<Slot> S;
  layout(B, &S);
  std::map<std::string, int> Addr;
  for (size_t I = 0; I < B.size(); ++I)
    for (auto &L : B[I].Labels)
      Addr[L] = S[I].Addr;
  static Regex Set("^(\\$set[[:space:]]+\\$r[0-9]+[[:space:]]+0[[:space:]]+)([A-Za-z_][A-Za-z0-9_]*)[[:space:]]*$");
  static Regex ICall("^\\$call[[:space:]]+\\$r[0-9]+");
  for (size_t I = 0; I < B.size(); ++I)
    for (size_t Q = 0; Q < B[I].Ins.size(); ++Q) {
      SmallVector<StringRef, 3> M;
      std::string T = B[I].Ins[Q];
      if (!Set.match(T, &M))
        continue;
      std::string Pre = M[1].str(), Name = M[2].str();
      int Target = -1;
      if (StringRef(Name).starts_with("__icall_")) {
        for (size_t I2 = I, Q2 = Q + 1; I2 < B.size() && Target < 0; ++I2, Q2 = 0)
          for (; Q2 < B[I2].Ins.size(); ++Q2)
            if (ICall.match(B[I2].Ins[Q2])) {
              Target = S[I2].Addr;
              break;
            }
        if (Target < 0) {
          Err = "indirect-call placeholder '" + Name + "' has no following register-indirect $call";
          return false;
        }
      } else {
        auto It = Addr.find(Name);
        if (It == Addr.end()) {
          Err = "$set references unknown code label '" + Name + "'";
          return false;
        }
        Target = It->second;
        // a label past 0xFFFF means the image is > 65,535 words, so it can never fit IMEM (4,096): leave the label
        // unresolved and let finish()'s caller report "does not fit IMEM" + apara.image.fit = 0, so the R1 guard
        // retries; a hard error here crashed llc before that check (HIL Phase A1, dm008 hand IR, 2026-11-29)
        if (Target > 0xFFFF) {
          if (!LabelOverflowSoft) {
            Err = "code label '" + Name + "' address exceeds $set's 16-bit immediate field";
            return false;
          }
          errs() << "APARA: code label '" << Name << "' past 0xFFFF left unresolved (image too big)\n";
          continue;
        }
      }
      B[I].Ins[Q] = Pre + std::to_string(Target);
    }
  return true;
}
} // namespace

std::string llvm::APARAImage::finish(const std::string &Text, std::string &Err, int &Words, bool &InRange) {
  std::vector<std::string> Header;
  auto B = parse(Text, Header);
  mergeLabels(B);
  widen(B);
  if (!violations(B).empty()) {
    relax(B);
    // an island's skip label can land on a bundle that already has one; mcode_align asserts on two labels for one
    // bundle (Calculate_Pad_For_Alignment, capacity 0): merge again (found 2026-11-20: u5_sieve with the R1 budget)
    mergeLabels(B);
  }
  resolveLabels(B, Err);
  Words = layout(B, nullptr);
  InRange = violations(B).empty();
  std::string Out;
  for (auto &H : Header)
    Out += H + "\n";
  Out += "\n";                                     // the Python tail's output has a blank line after the header
  for (auto &X : B) {
    for (auto &L : X.Labels)
      Out += L + ":\n";
    Out += "||\n";
    for (auto &T : X.Ins)
      Out += "    " + T + "\n";
    Out += ";\n";
  }
  return Out;
}
