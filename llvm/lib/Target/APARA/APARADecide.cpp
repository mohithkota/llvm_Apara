//===-- APARADecide.cpp - one place that decides loop transforms (MACRO step 1) ===//
//
// MACRO tuning (2026-11-30): the "single body" that decides per loop instead of global on/off switches, in the
// pattern of LLVM's InlineAdvisor (advisor + pluggable policies, ReplayInlineAdvisor = decisions from a file).
// Step 1 = the replay policy only: runs at the vectorizer start; for every loop it computes a site key
//   <file>:<function>:<line>:<col>#<index>   (header debug location when present; index = loop order in the function)
// and its features; -apara-decide-dump prints them (stderr, one line per loop); -apara-decide-file=F applies the
// decisions listed in F ("<key> interleave=<N>" per line; lines starting with '#' or '//' are comments) as llvm.loop.interleave.count metadata,
// which LoopVectorize obeys (LoopVectorizeHints). A key may omit the line:col part ("<function>#<index>").
// Nothing happens without the options. Later steps: analytic bundle model + history table as further policies.
//
//===----------------------------------------------------------------------===//
#include "APARAVaStart.h"
#include "APARATargetTransformInfo.h"   // APARAImemGuard (R1 retry level)
#include "llvm/ADT/StringMap.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/IR/DebugInfoMetadata.h"
#include "llvm/IR/Function.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/MemoryBuffer.h"
#include "llvm/Support/Path.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Transforms/Utils/LoopUtils.h"

using namespace llvm;

static cl::opt<bool> DecideDump("apara-decide-dump", cl::init(false),
                                cl::desc("APARA decide: print every loop's site key and features"));
static cl::opt<std::string> DecideFile("apara-decide-file", cl::init(""),
                                       cl::desc("APARA decide: per-loop decisions (replay policy)"));
static cl::opt<std::string> DecideHistory("apara-decide-history", cl::init(""),
    cl::desc("APARA decide: history table, feature class -> interleave (policy for loops without a per-site entry)"));

// Feature class of a loop (the history table's key): constant / runtime trip count, trip-count class (the constant
// count, else SCEV's maximum), body size class, single / multi block. Same formula as tools/decide_table.py.
static std::string featureClass(bool Const, unsigned TC, unsigned Insts, unsigned Blocks) {
  const char *T = TC == 0 ? "u" : TC < 16 ? "lt16" : TC < 32 ? "16" : TC < 64 ? "32" : TC < 128 ? "64" : "128";
  const char *I = Insts <= 8 ? "s" : Insts <= 14 ? "m" : "l";
  return std::string(Const ? "c" : "r") + "|" + T + "|" + I + "|" + (Blocks == 1 ? "b1" : "bn");
}

namespace {
// decision kinds and the standard loop metadata LLVM's own passes obey
const struct { const char *Name, *MD; } Kinds[] = {
    {"interleave", "llvm.loop.apara.ic"},                  // LoopVectorize: refines its count only when it vectorizes
    {"force_interleave", "llvm.loop.interleave.count"},    // LoopVectorize: forcing hint (replay experiments only)
    {"unroll", "llvm.loop.unroll.count"},                  // LoopUnroll (after the vectorizer)
    {"jam", "llvm.loop.unroll_and_jam.count"},             // LoopUnrollAndJam (-enable-unroll-and-jam)
    {"unroll_full", "llvm.loop.unroll.full"},              // LoopUnroll full unroll; written `unroll=full` (2026-12-05,
                                                           // gap3 G2-b: the per-loop form of -apara-unroll-plan)
};
using Entry = StringMap<unsigned>;                         // kind -> count
struct Decisions {
  StringMap<Entry> Site;                                   // site key -> decisions (replay)
  StringMap<Entry> Hist;                                   // feature class -> decisions (history table)
  bool Loaded = false;
  static void read(const std::string &Path, StringMap<Entry> &Into) {
    auto B = MemoryBuffer::getFile(Path);
    if (!B) {
      errs() << "apara-decide: cannot read " << Path << "\n";
      return;
    }
    SmallVector<StringRef, 64> Lines;
    (*B)->getBuffer().split(Lines, '\n');
    for (StringRef L : Lines) {
      L = L.trim();                                        // keys contain '#': comments only at the line start
      if (L.empty() || L.starts_with("#") || L.starts_with("//"))
        continue;
      SmallVector<StringRef, 8> W;
      L.split(W, ' ', -1, false);
      for (unsigned K = 1; K < W.size(); ++K) {
        if (W[K] == "|")
          break;                                           // evidence columns of the history table
        auto [Kind, Val] = W[K].split('=');
        if (Kind == "unroll" && Val == "full") {             // full unrolling: LLVM's own hint, no count
          Into[W[0]]["unroll_full"] = 1;
          continue;
        }
        unsigned N;
        for (auto &Kd : Kinds)
          if (Kind == Kd.Name && !Val.getAsInteger(10, N))
            Into[W[0]][Kind] = N;
      }
    }
  }
  void load() {
    if (Loaded)
      return;
    Loaded = true;
    if (!DecideFile.empty())
      read(DecideFile, Site);
    if (!DecideHistory.empty())
      read(DecideHistory, Hist);
  }
};
Decisions &decisions() {
  static Decisions D;
  D.load();
  return D;
}
// History entries are per feature class, so they are filtered by loop position: jam acts on outer loops, the
// other kinds on innermost loops. Per-site (replay) entries apply as written.
bool apply(Loop *L, const Entry &E, const std::string &Key, const char *Why, bool ByClass = false) {
  bool C = false;
  for (auto &Kd : Kinds) {
    auto It = E.find(Kd.Name);
    if (It == E.end())
      continue;
    if (ByClass && (StringRef(Kd.Name) == "jam") == L->isInnermost())
      continue;
    // the R1 IMEM guard has the last word: on a retry (level >= 1) forced size-growing decisions are dropped, so the
    // guard can shrink the program as before (fixSLI unroll eval: 17 programs no longer fitted IMEM)
    if (APARAImemGuard >= 1 && (StringRef(Kd.Name).starts_with("unroll") || StringRef(Kd.Name) == "jam"))
      continue;
    addStringMetadataToLoop(L, Kd.MD, It->second);
    C = true;
    if (DecideDump)
      errs() << "apara-decide " << Why << " " << Key << " " << Kd.Name << "=" << It->second << "\n";
  }
  return C;
}
} // namespace

PreservedAnalyses APARADecidePass::run(Function &F, FunctionAnalysisManager &AM) {
  if (!DecideDump && DecideFile.empty() && DecideHistory.empty())
    return PreservedAnalyses::all();
  auto &LI = AM.getResult<LoopAnalysis>(F);
  auto &SE = AM.getResult<ScalarEvolutionAnalysis>(F);
  Decisions &D = decisions();
  bool Changed = false;
  unsigned Index = 0;
  for (Loop *L : LI.getLoopsInPreorder()) {
    unsigned Idx = Index++;
    std::string Loc;
    if (DILocation *DL = L->getStartLoc().get())
      Loc = ":" + std::to_string(DL->getLine()) + ":" + std::to_string(DL->getColumn());
    // file:function:line:col#index (keys of different programs never collide); without the file / location as fallbacks
    std::string File = sys::path::filename(F.getParent()->getSourceFileName()).str();
    std::string Key = File + ":" + F.getName().str() + Loc + "#" + std::to_string(Idx);
    std::string NoFile = F.getName().str() + Loc + "#" + std::to_string(Idx);
    std::string Short = F.getName().str() + "#" + std::to_string(Idx);
    unsigned Insts = 0;
    for (BasicBlock *B : L->blocks())
      Insts += B->size();
    unsigned CTC = SE.getSmallConstantTripCount(L), MTC = SE.getSmallConstantMaxTripCount(L);
    std::string Cls = featureClass(CTC != 0, CTC ? CTC : MTC, Insts, L->getNumBlocks());
    if (DecideDump) {
      std::optional<unsigned> Est = getLoopEstimatedTripCount(L);
      errs() << "apara-decide loop " << Key << " depth=" << L->getLoopDepth() << " innermost=" << L->isInnermost()
             << " blocks=" << L->getNumBlocks() << " insts=" << Insts << " tc=" << SE.getSmallConstantTripCount(L)
             << " maxtc=" << SE.getSmallConstantMaxTripCount(L) << " esttc=" << (Est ? int(*Est) : -1)
             << " class=" << Cls << "\n";
    }
    auto It = D.Site.find(Key);
    if (It == D.Site.end())
      It = D.Site.find(NoFile);
    if (It == D.Site.end())
      It = D.Site.find(Short);
    if (It != D.Site.end()) {
      Changed |= apply(L, It->second, Key, "apply");
      continue;
    }
    auto H = D.Hist.find(Cls);                             // history table: by feature class
    if (H != D.Hist.end())
      Changed |= apply(L, H->second, Key + " class=" + Cls, "history", /*ByClass=*/true);
  }
  return Changed ? PreservedAnalyses::none() : PreservedAnalyses::all();
}
