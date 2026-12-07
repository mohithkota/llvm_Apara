//===- APARAPolicy.cpp - the APARA C subset, checked inside clang ---------------------------------------------===//
//
// FE3 (2026-11-18): production's subset rules (hybrid/policy_ast.py, compiler/c_contract.py, c_policy.py tables)
// ported into clang as a plugin that runs before code generation. The APARA toolchain loads it for every
// `clang --target=apara` compile. The first violation (production's precedence and order) is reported as
//   error: REFUSED: <production's message> [file:line:col]
// Ported so far, in production's order: P1 program termination, attributes / inline asm; P2 the datatype checker;
// P3 float values, concurrency (D6), pointer -> integer (B29), byte views (B37); P4 relational pointer
// comparisons within one object (B31, hybrid/ptr_provenance.py); P5 clang's specifier errors and GNU / C23 extensions
// (policy_ast._specifier_error, _extension_error, _gnu_node_error). Every rule of policy_ast.check is ported.
// Rules not yet ported are still checked by llvm_frontend/t1/policy_check.py after this plugin accepts.
//
//===----------------------------------------------------------------------------------------------------------===//
#include "clang/AST/ASTConsumer.h"
#include "clang/AST/ASTContext.h"
#include "clang/AST/Attr.h"
#include "clang/AST/ParentMapContext.h"
#include "clang/AST/RecursiveASTVisitor.h"
#include "clang/Basic/SourceManager.h"
#include "clang/Frontend/CompilerInstance.h"
#include "clang/Frontend/FrontendPluginRegistry.h"
#include "clang/Lex/HeaderSearchOptions.h"
#include "llvm/ADT/StringSet.h"
#include "llvm/Support/FileSystem.h"
#include "llvm/Support/Path.h"
#include "llvm/Support/Regex.h"
#include "clang/Lex/Lexer.h"
#include "llvm/Support/MemoryBuffer.h"
#include "llvm/ADT/StringExtras.h"
#include <map>
#include <optional>
#include <set>
#include <functional>
#include <tuple>
#include <vector>

using namespace clang;

namespace {

struct Pos {
  std::string File;
  unsigned Line = 0, Col = 0;
  bool Valid = false;
  std::string str() const { return File + ":" + std::to_string(Line) + ":" + std::to_string(Col); }
};

struct Found {           // production sorts found tuples (line, col, message): ties go to the smaller message
  unsigned Line, Col;
  std::string Msg;
  bool operator<(const Found &O) const { return std::tie(Line, Col, Msg) < std::tie(O.Line, O.Col, O.Msg); }
};

// production's tables, generated (one source of truth): llvm_frontend/gen_apara_tables.py
#include "APARAPolicyTables.inc"

bool isWordStart(char C) { return llvm::isAlpha(C) || C == '_'; }
bool isWordChar(char C) { return llvm::isAlnum(C) || C == '_'; }
// _TOKEN = [A-Za-z_]\w*|\d+|\S
std::vector<std::string> tokens(StringRef S) {
  std::vector<std::string> T;
  for (size_t I = 0; I < S.size();) {
    char C = S[I];
    if (isWordStart(C)) {
      size_t J = I + 1;
      while (J < S.size() && isWordChar(S[J]))
        ++J;
      T.push_back(S.substr(I, J - I).str());
      I = J;
    } else if (llvm::isDigit(C)) {
      size_t J = I + 1;
      while (J < S.size() && llvm::isDigit(S[J]))
        ++J;
      T.push_back(S.substr(I, J - I).str());
      I = J;
    } else if (llvm::isSpace(C)) {
      ++I;
    } else {
      T.push_back(std::string(1, C));
      ++I;
    }
  }
  return T;
}
// _WORD.findall
std::vector<std::string> words(StringRef S) {
  std::vector<std::string> W;
  for (size_t I = 0; I < S.size();) {
    if (isWordStart(S[I])) {
      size_t J = I + 1;
      while (J < S.size() && isWordChar(S[J]))
        ++J;
      W.push_back(S.substr(I, J - I).str());
      I = J;
    } else
      ++I;
  }
  return W;
}
bool isWord(const std::string &W) { return !W.empty() && isWordStart(W[0]); }
std::string join(const std::vector<std::string> &V) {
  std::string R;
  for (auto &X : V)
    R += (R.empty() ? "" : " ") + X;
  return R;
}
// apara_types.canonical
std::optional<std::string> canonical(const std::vector<std::string> &Names) {
  std::vector<std::string> W;
  for (auto &N : Names)
    if (!CanonQualifiers.count(N))
      W.push_back(N);
  if (W.size() == 1 && Aliases.count(W[0]))
    return Aliases.at(W[0]);
  if (W.empty())
    return std::nullopt;
  std::map<std::string, int> N;
  for (auto &X : W)
    N[X]++;
  for (auto &KV : N)
    if (!std::set<std::string>{"signed", "unsigned", "char", "short", "int", "long", "float", "double", "_Bool"}
             .count(KV.first))
      return std::nullopt;
  if (N.count("signed") + N.count("unsigned") > 1 || N["signed"] > 1 || N["unsigned"] > 1)
    return std::nullopt;
  bool Uns = N.count("unsigned") && N["unsigned"], Sig = N.count("signed") && N["signed"];
  std::map<std::string, int> Rest;
  for (auto &KV : N)
    if (KV.first != "signed" && KV.first != "unsigned" && KV.second)
      Rest[KV.first] = KV.second;
  if (Rest == std::map<std::string, int>{{"_Bool", 1}})
    return (Uns || Sig) ? std::nullopt : std::optional<std::string>("_Bool");
  if (Rest == std::map<std::string, int>{{"float", 1}} || Rest == std::map<std::string, int>{{"double", 1}})
    return (Uns || Sig) ? std::nullopt : std::optional<std::string>(Rest.begin()->first);
  if (Rest == std::map<std::string, int>{{"char", 1}})
    return std::string(Uns ? "unsigned char" : Sig ? "signed char" : "char");
  if (Rest.count("int") && Rest["int"] > 1)
    return std::nullopt;
  Rest.erase("int");
  std::string Base;
  if (Rest.empty())
    Base = "int";
  else if (Rest == std::map<std::string, int>{{"short", 1}})
    Base = "short";
  else if (Rest == std::map<std::string, int>{{"long", 1}})
    Base = "long";
  else if (Rest == std::map<std::string, int>{{"long", 2}})
    Base = "long long";
  else
    return std::nullopt;
  return Uns ? "unsigned " + Base : Base;
}

const char *attrName(const Attr *A) {
  switch (A->getKind()) {
#define ATTR(X)                                                                                                    \
  case attr::X:                                                                                                    \
    return #X;
#include "clang/Basic/AttrList.inc"
#undef ATTR
  }
  return "";
}

// ---- P5 support: clang's own diagnostics, as production read them from clang's stderr --------------------------
struct DiagRec {
  std::string File, Msg, Flag;
  unsigned Line = 0, Col = 0;
};
// production enables these warning groups for its syntax-tree run (policy_ast.EXTENSION_WARNINGS)
const char *const ExtensionGroups[] = {"gnu", "language-extension-token", "zero-length-array", "c23-extensions",
                                       "pointer-arith", "microsoft"};
class Capture : public DiagnosticConsumer {
  DiagnosticConsumer *Inner;
  std::unique_ptr<DiagnosticConsumer> Owned;

public:
  std::vector<DiagRec> Recs;
  std::set<unsigned> Swallow;            // extension diagnostics turned on only for this check: recorded, not shown
  Capture(DiagnosticConsumer *I, std::unique_ptr<DiagnosticConsumer> O) : Inner(I), Owned(std::move(O)) {}
  void BeginSourceFile(const LangOptions &LO, const Preprocessor *PP) override { Inner->BeginSourceFile(LO, PP); }
  void EndSourceFile() override { Inner->EndSourceFile(); }
  void finish() override { Inner->finish(); }
  bool IncludeInDiagnosticCounts() const override { return Inner->IncludeInDiagnosticCounts(); }
  void HandleDiagnostic(DiagnosticsEngine::Level L, const Diagnostic &Info) override {
    if (Info.hasSourceManager() && Info.getLocation().isValid()) {
      SourceManager &SM = Info.getSourceManager();
      PresumedLoc PL = SM.getPresumedLoc(SM.getExpansionLoc(Info.getLocation()));
      if (PL.isValid()) {
        DiagRec R;
        R.File = PL.getFilename();
        R.Line = PL.getLine();
        R.Col = PL.getColumn();
        SmallString<256> M;
        Info.FormatDiagnostic(M);
        R.Msg = std::string(M);
        R.Flag = DiagnosticIDs::getWarningOptionForDiag(Info.getID()).str();
        Recs.push_back(R);
      }
    }
    if (L == DiagnosticsEngine::Remark && Swallow.count(Info.getID()))
      return;
    DiagnosticConsumer::HandleDiagnostic(L, Info);
    Inner->HandleDiagnostic(L, Info);
  }
};

class Policy : public RecursiveASTVisitor<Policy> {
  ASTContext &Ctx;
  SourceManager &SM;
  std::vector<std::string> SystemDirs;
  llvm::StringSet<> Termination, NoEffect, NoEffectLower;

public:
  std::vector<Found> Term, AttrErr;
  // ---- P2: policy_ast._Checker (the datatype subset) ----
  bool Numbering = true;                         // pass 1 numbers every node in preorder; pass 2 checks
  std::map<const void *, double> Index;          // node -> preorder position
  std::map<const void *, const void *> Parent;   // node -> parent node
  std::vector<const void *> NodeStack;
  unsigned Counter = 0;
  std::map<std::string, std::string> Typedefs;   // name -> underlying qualType (first declaration)
  struct CFound {
    double Key;
    unsigned Seq;
    std::string Msg;
    bool operator<(const CFound &O) const { return std::tie(Key, Seq, Msg) < std::tie(O.Key, O.Seq, O.Msg); }
  };
  std::vector<CFound> Checker;
  std::vector<std::pair<Found, int>> Strings;   // own string literals
  std::optional<double> KeyOverride;
  std::string AsmFirst;                          // first own asm node in preorder (Checker.run raises it first)
  // ---- P3: float_error, concurrency_error, pointer_to_integer_error, byte_view_error (first in preorder) ----
  struct First {
    double Key = 1e300;
    std::string Msg;
    void offer(double K, const std::string &M) {
      if (K < Key) {
        Key = K;
        Msg = M;
      }
    }
  } FloatErr, Concurrency, PtrToInt, ByteView;
  // FE5 (owner 2026-11-18, option B strict): a char view of a non-char object is a CANDIDATE; it is refused (B37)
  // unless ByteTransport proves its bytes only move from one char view to another, unchanged (see below)
  struct ViewCand {
    double Key;
    std::string Msg;
    const CastExpr *Cast;
    Pos At;
  };
  std::vector<ViewCand> ByteViewCands;
  std::vector<std::pair<double, std::pair<const BinaryOperator *, Pos>>> Relational;   // own pointer `<` `>` `<=` `>=`
  std::vector<Found> ExtAst, GnuNodes;          // policy_ast._extension_error (tree part), _gnu_node_error
  void typeofCheck(const Pos &P, const std::string &QT) {
    static llvm::Regex RE("(^|[^A-Za-z0-9_])(typeof([^A-Za-z0-9_]|$)|__typeof)");
    if (RE.match(QT))
      ExtAst.push_back({P.Line, P.Col, "unsupported C extension: `typeof` / `__typeof__` (GNU); APARA accepts ISO C11 [" +
                                           P.str() + "]"});
  }

  Policy(ASTContext &C, const std::string &ResourceDir) : Ctx(C), SM(C.getSourceManager()) {
    for (std::string D : {ResourceDir + "/include", std::string("/usr"), std::string("/lib"), std::string("/opt")}) {
      SmallString<256> R;
      if (llvm::sys::fs::real_path(D, R))
        R = D;
      SystemDirs.push_back(std::string(R) + "/");
    }
    for (const std::string &F : TerminationFuncs)
      Termination.insert(F);
    for (const std::string &A : NoEffectAttrs) {
      NoEffect.insert(A);
      NoEffectLower.insert(StringRef(A).lower());
    }
  }
  bool shouldVisitImplicitCode() const { return true; }

  // clang_facts._walk: a node without a location of its own takes its parent's
  std::vector<Pos> Stack;
  Pos at(SourceLocation L) {
    Pos P = pos(L);
    if (!P.Valid && !Stack.empty())
      P = Stack.back();
    return P;
  }
  bool TraverseDecl(Decl *D) {
    if (!D)
      return true;
    Stack.push_back(at(D->getLocation()));
    enter(D);
    bool R = RecursiveASTVisitor::TraverseDecl(D);
    NodeStack.pop_back();
    Stack.pop_back();
    return R;
  }
  bool TraverseStmt(Stmt *S, DataRecursionQueue * = nullptr) {
    if (!S)
      return true;
    Stack.push_back(at(S->getBeginLoc()));
    enter(S);
    bool R = RecursiveASTVisitor::TraverseStmt(S, nullptr);
    NodeStack.pop_back();
    Stack.pop_back();
    return R;
  }

  void enter(const void *N) {
    if (Numbering) {
      if (!Index.count(N))
        Index[N] = Counter++;
      Parent[N] = NodeStack.empty() ? nullptr : NodeStack.back();
    }
    NodeStack.push_back(N);
  }
  double idx(const void *N) { auto I = Index.find(N); return I == Index.end() ? 0 : I->second; }

  // ---- source text helpers (clang_facts.Facts.tu / LineMap) ----
  // [begin, end-token-end) of a node's range at its expansion points, in one file; empty when not one file
  std::pair<SourceLocation, std::string> rawText(SourceRange R) {
    SourceLocation B = SM.getExpansionLoc(R.getBegin()), E = SM.getExpansionLoc(R.getEnd());
    if (B.isInvalid() || E.isInvalid() || SM.getFileID(B) != SM.getFileID(E))
      return {B, ""};
    unsigned BO = SM.getFileOffset(B), EO = SM.getFileOffset(E) + Lexer::MeasureTokenLength(E, SM, Ctx.getLangOpts());
    if (EO < BO)
      EO = BO;
    bool Inv = false;
    StringRef Buf = SM.getBufferData(SM.getFileID(B), &Inv);
    if (Inv || EO > Buf.size())
      return {B, ""};
    return {B, Buf.substr(BO, EO - BO).str()};
  }
  std::string tokenText(SourceLocation L) {
    if (L.isInvalid())
      return "";
    L = SM.getSpellingLoc(L);
    return Lexer::getSourceText(CharSourceRange::getTokenRange(L), SM, Ctx.getLangOpts()).str();
  }
  // _Checker.word_pos: first occurrence of `W` as a whole word inside the node's range
  std::optional<Pos> wordPos(SourceRange R, const std::string &W) {
    auto [B, Raw] = rawText(R);
    if (Raw.empty())
      return std::nullopt;
    for (size_t I = Raw.find(W); I != std::string::npos; I = Raw.find(W, I + 1)) {
      bool L = I == 0 || !isWordChar(Raw[I - 1]);
      bool Rt = I + W.size() >= Raw.size() || !isWordChar(Raw[I + W.size()]);
      if (L && Rt) {
        Pos P = pos(B.getLocWithOffset(I));
        if (P.Valid)
          return P;
        return std::nullopt;
      }
    }
    return std::nullopt;
  }
  // _Checker.record_pos
  std::optional<Pos> recordPos(const TagDecl *T) {
    if (!T)
      return std::nullopt;
    auto *RD = dyn_cast<RecordDecl>(T);
    if (!T->getName().empty() && !(RD && RD->isAnonymousStructOrUnion())) {
      Pos P = pos(T->getLocation());
      if (P.Valid)
        return P;
      return std::nullopt;
    }
    SourceLocation B = SM.getExpansionLoc(T->getBeginLoc());
    if (B.isInvalid())
      return std::nullopt;
    bool Inv = false;
    StringRef Buf = SM.getBufferData(SM.getFileID(B), &Inv);
    unsigned O = SM.getFileOffset(B);
    if (Inv || O >= Buf.size())
      return std::nullopt;
    size_t I = Buf.substr(O, 4000).find('{');
    if (I == StringRef::npos)
      return std::nullopt;
    Pos P = pos(B.getLocWithOffset(I));
    if (P.Valid)
      return P;
    return std::nullopt;
  }

  void fail(const void *Node, const Pos &NodePos, const std::string &What, std::optional<Pos> At = std::nullopt) {
    Pos P = At ? *At : NodePos;
    double K = KeyOverride ? *KeyOverride : idx(Node);
    Checker.push_back({K, (unsigned)Checker.size(), "datatype error: " + What + " [" + P.str() + "]"});
  }

  // _Checker.resolve
  std::optional<std::vector<std::string>> resolve(const std::string &Name, std::set<std::string> Seen = {}) {
    auto It = Typedefs.find(Name);
    if (It == Typedefs.end() || Seen.count(Name))
      return std::nullopt;
    const std::string &T = It->second;
    auto Ws = words(T);
    if (T.find_first_of("*[(") != std::string::npos || (!Ws.empty() && Tag.count(Ws[0])))
      return std::nullopt;
    std::vector<std::string> W;
    for (auto &X : Ws)
      if (!Qual.count(X))
        W.push_back(X);
    if (W.size() == 1 && RejectedTypedefNames.count(W[0]))
      return W;
    if (W.size() == 1 && Typedefs.count(W[0]) && !Spec.count(W[0])) {
      Seen.insert(Name);
      return resolve(W[0], Seen);
    }
    return W;
  }

  // _Checker.check_type_string
  void checkTypeString(const void *Node, const Pos &NP, SourceRange R, const std::string &TS) {
    if (TS.find("_Atomic") != std::string::npos)
      fail(Node, NP, AtomicMsg, wordPos(R, "_Atomic"));
    auto W = tokens(TS);
    std::vector<std::string> Run;
    auto Flush = [&]() {
      if (Run.empty())
        return;
      for (auto &X : Run) {
        if (StringRef(X).starts_with("_BitInt("))
          break;
        if (RejectedWords.count(X)) {
          fail(Node, NP, "`" + join(Run) + "`: " + RejectedWords.at(X), wordPos(R, Run[0]));
          return;
        }
      }
      if ((Run.size() == 1 && Run[0] == "void") || canonical(Run))
        return;
      fail(Node, NP, "`" + join(Run) + "` is not a supported type (unknown or invalid type specifiers)",
           wordPos(R, Run[0]));
    };
    for (size_t I = 0; I < W.size(); ++I) {
      const std::string &X = W[I];
      if (Spec.count(X)) {
        if (X == "_BitInt" && I + 1 < W.size() && W[I + 1] == "(" && W.size() > I + 3) {
          Run.push_back("_BitInt(" + W[I + 2] + ")");
          I += 3;
          continue;
        }
        Run.push_back(X);
        continue;
      }
      Flush();
      Run.clear();
      if (!isWord(X))
        continue;
      if (Tag.count(X)) {
        ++I;
        continue;
      }
      if (Qual.count(X) || X == "__attribute__" || X == "unnamed" || X == "anonymous" || X == "at" ||
          X == "struct" || X == "union")
        continue;
      if (RejectedTypedefNames.count(X)) {
        fail(Node, NP, RejectedTypedefNames.at(X), wordPos(R, X));
        continue;
      }
      if (Typedefs.count(X)) {
        auto Base = resolve(X);
        if (Base && !Base->empty()) {
          bool Done = false;
          for (auto &B : *Base)
            if (RejectedWords.count(B)) {
              fail(Node, NP, "`" + X + "` is `" + join(*Base) + "`: " + RejectedWords.at(B), wordPos(R, X));
              Done = true;
              break;
            }
          if (!Done && Base->size() == 1 && RejectedTypedefNames.count((*Base)[0]))
            fail(Node, NP, "`" + X + "` is `" + (*Base)[0] + "`: " + RejectedTypedefNames.at((*Base)[0]),
                 wordPos(R, X));
        }
      }
    }
    Flush();
  }

  // createQualType: qualType and (when different) desugaredQualType
  std::pair<std::string, std::string> jsonType(QualType QT) {
    SplitQualType SQT = QT.split();
    std::string A = QualType::getAsString(SQT, Ctx.getPrintingPolicy()), B;
    if (!QT.isNull()) {
      SplitQualType D = QT.getSplitDesugaredType();
      if (D != SQT) {
        std::string DS = QualType::getAsString(D, Ctx.getPrintingPolicy());
        if (DS != A)
          B = DS;
      }
    }
    return {A, B};
  }
  // policy_ast.float_error / concurrency_error on one node that has a JSON `type`
  void typedNode(const void *N, const Pos &P, QualType T, const std::string &Kind) {
    auto [Q, D] = jsonType(T);
    for (const std::string &S : {Q, D})
      for (auto &W : words(S))
        if (FloatWords.count(W)) {
          FloatErr.offer(idx(N), "datatype error: floating-point values are not supported: APARA has no floating-point "
                                 "support (`" + Kind + "` of type `" + Q + "`) [" + P.str() + "]");
          goto concurrency;
        }
  concurrency:
    if (D.find("_Atomic") != std::string::npos)
      Concurrency.offer(idx(N), "datatype error: `" + Q + "` (`_Atomic`) is not supported: APARA has no atomic "
                                "semantics (D6) [" + P.str() + "]");
  }
  // policy_ast._pointee: 'v' void, 'c' char, 's<size>' scalar, 'a' aggregate, "" not a plain object pointer
  std::string pointee(std::string T, int Depth = 0) {
    T = StringRef(T).trim().str();
    if (Depth > 50 || T.empty() || T.back() != '*')
      return "";
    T = StringRef(T.substr(0, T.size() - 1)).trim().str();
    if (T.find_first_of("([") != std::string::npos)
      return "";
    std::vector<std::string> W;
    for (auto &X : words(T))
      if (!Qual.count(X))
        W.push_back(X);
    if (!T.empty() && T.back() == '*')
      return "s" + std::to_string(PointerBytes);
    if (W.empty())
      return "";
    if (W.size() == 1 && W[0] == "void")
      return "v";
    if (W[0] == "struct" || W[0] == "union")
      return "a";
    if (W[0] == "enum")
      return "s" + std::to_string(EnumBytes);
    if (W.size() == 1 && Typedefs.count(W[0]) && !Spec.count(W[0])) {
      const std::string &B = Typedefs[W[0]];
      return B.empty() ? "" : pointee(B + " *", Depth + 1);
    }
    auto C = canonical(W);
    if (!C)
      return "";
    if (*C == "char" || *C == "signed char" || *C == "unsigned char")
      return "c";
    return "s" + std::to_string(TypeSize.at(*C));
  }

  // _Checker.scalar_width
  std::optional<unsigned> scalarWidth(const std::string &TS, int Depth = 0) {
    if (TS.find('*') != std::string::npos)
      return PointerBytes;
    if (TS.find_first_of("[(") != std::string::npos || Depth > 50)
      return std::nullopt;
    std::vector<std::string> W;
    for (auto &X : words(TS))
      if (!Qual.count(X))
        W.push_back(X);
    if (!W.empty() && W[0] == "enum")
      return EnumBytes;
    if (!W.empty() && (W[0] == "struct" || W[0] == "union"))
      return std::nullopt;
    if (W.size() == 1 && Typedefs.count(W[0]) && !Spec.count(W[0])) {
      const std::string &T = Typedefs[W[0]];
      if (T.empty())
        return std::nullopt;
      return scalarWidth(T, Depth + 1);
    }
    auto C = W.empty() ? std::nullopt : canonical(W);
    if (!C)
      return std::nullopt;
    return TypeSize.at(*C);
  }

  // clang_facts.pos: the expansion point, as written in the original file (line markers respected)
  Pos pos(SourceLocation L) {
    Pos P;
    if (L.isInvalid())
      return P;
    PresumedLoc PL = SM.getPresumedLoc(SM.getExpansionLoc(L));
    if (PL.isInvalid())
      return P;
    P.File = PL.getFilename();
    P.Line = PL.getLine();
    P.Col = PL.getColumn();
    P.Valid = true;
    return P;
  }
  // policy_ast._own
  bool own(const Pos &P) {
    if (!P.Valid || P.File.empty() || P.File == "<built-in>" || P.File == "<command-line>" || P.File == "<tu>")
      return false;
    if (!StringRef(P.File).ends_with(".h"))
      return true;
    if (!llvm::sys::path::is_absolute(P.File))
      return true;
    SmallString<256> R;
    if (llvm::sys::fs::real_path(P.File, R))
      R = P.File;
    for (const std::string &D : SystemDirs)
      if (StringRef(R).starts_with(D))
        return false;
    return true;
  }
  std::string qualType(QualType T) { return T.getAsString(Ctx.getPrintingPolicy()); }

  void termination(const Pos &P, StringRef Name) {
    if (!Termination.count(Name))
      return;
    std::string M = TermMsg;
    M.replace(M.find('\x01'), 1, Name.str());
    M.replace(M.find('\x02'), 1, P.str());
    Term.push_back({P.Line, P.Col, M});
  }
  // policy_ast._attribute_error, the type-attribute part: `__attribute__((x` in a written type string
  void typeAttrs(const Pos &P, const std::string &QT) {
    if (QT.find("__attribute__") == std::string::npos)
      return;
    static llvm::Regex RE("__attribute__\\(\\([[:space:]]*_*([A-Za-z0-9_]+)");
    StringRef Rest(QT);
    SmallVector<StringRef, 2> M;
    while (RE.match(Rest, &M)) {
      // python: _*(\w+?)_*\s*[(),] -- the name without surrounding underscores
      StringRef N = M[1];
      size_t After = Rest.find(M[0]) + M[0].size();
      while (N.ends_with("_"))
        N = N.drop_back();
      std::string Key;
      for (char C : N)
        if (C != '_')
          Key += llvm::toLower(C);
      if (!NoEffectLower.count(Key)) {
        AttrErr.push_back({P.Line, P.Col, "attribute `" + N.str() + "` changes layout or meaning and is not supported [" +
                                              P.str() + "]"});
        return;
      }
      Rest = Rest.substr(After);
    }
  }

  bool VisitDecl(Decl *D) {
    Pos P = Stack.empty() ? pos(D->getLocation()) : Stack.back();
    if (Numbering) {
      if (auto *TD = dyn_cast<TypedefDecl>(D))
        if (!TD->getName().empty() && !Typedefs.count(TD->getName().str()))
          Typedefs[TD->getName().str()] = qualType(TD->getUnderlyingType());
      return true;
    }
    if (!own(P) || D->isImplicit())
      return true;
    checkerDecl(D, P);
    if (auto *TD = dyn_cast<TypedefDecl>(D))
      typeofCheck(P, qualType(TD->getUnderlyingType()));
    else if (isa<VarDecl, FieldDecl, FunctionDecl>(D))
      typeofCheck(P, qualType(cast<ValueDecl>(D)->getType()));
    std::string Kind = std::string(D->getDeclKindName()) + "Decl";
    if (auto *TD = dyn_cast<TypedefDecl>(D))
      typedNode(D, P, TD->getUnderlyingType(), Kind);
    else if (isa<VarDecl, FieldDecl, FunctionDecl, EnumConstantDecl>(D))
      typedNode(D, P, cast<ValueDecl>(D)->getType(), Kind);
    if (auto *VD = dyn_cast<VarDecl>(D))
      if (VD->getTLSKind() != VarDecl::TLS_None || VD->getTSCSpec() != TSCS_unspecified)   // APARA has no TLS:
        // clang refuses it for the target and drops the TLS kind; the written specifier stays
        Concurrency.offer(idx(D), "datatype error: `_Thread_local` is not supported: APARA has one thread and no "
                                  "thread runtime (D6) [" + P.str() + "]");
    if (auto *FD = dyn_cast<FunctionDecl>(D))
      termination(P, FD->getName());
    if (isa<FileScopeAsmDecl>(D))
      AttrErr.push_back({P.Line, P.Col, "inline asm is not supported [" + P.str() + "]"});
    if (auto *VD = dyn_cast<ValueDecl>(D))
      if (isa<VarDecl, FieldDecl, FunctionDecl>(D))
        typeAttrs(P, qualType(VD->getType()));
    if (auto *TD = dyn_cast<TypedefDecl>(D))
      typeAttrs(P, qualType(TD->getUnderlyingType()));
    for (const Attr *A : D->attrs()) {
      Pos AP = pos(A->getRange().getBegin());
      if (!AP.Valid)
        AP = P;                                  // an attribute without a range: its declaration's position
      if (!own(AP) || A->isImplicit())
        continue;
      if (isa<AsmLabelAttr>(A))
        AttrErr.push_back({AP.Line, AP.Col, "inline asm is not supported (an asm label) [" + AP.str() + "]"});
      else if (!NoEffect.count(attrName(A)))
        AttrErr.push_back({AP.Line, AP.Col, "attribute `" + StringRef(attrName(A)).lower() +
                                                "` changes layout or meaning and is not supported [" + AP.str() + "]"});
    }
    return true;
  }
  bool VisitStmt(Stmt *S) {
    Pos P = Stack.empty() ? pos(S->getBeginLoc()) : Stack.back();
    if (Numbering || !own(P))
      return true;
    checkerStmt(S, P);
    const std::string At = " [" + P.str() + "]";
    if (isa<CStyleCastExpr, CompoundLiteralExpr, VAArgExpr>(S))
      typeofCheck(P, qualType(cast<Expr>(S)->getType()));
    if (auto *U = dyn_cast<UnaryExprOrTypeTraitExpr>(S))
      if (!U->isArgumentType() && (U->getKind() == UETT_AlignOf || U->getKind() == UETT_PreferredAlignOf))
        ExtAst.push_back({P.Line, P.Col, "unsupported C extension: `__alignof__` / `_Alignof` of an expression (GNU); "
                                         "APARA accepts ISO C11" + At});
    if (auto *DR = dyn_cast<DeclRefExpr>(S))
      if (auto *FD = dyn_cast<FunctionDecl>(DR->getDecl()))
        // __builtin_apara_*: the APARA-C macro layer (apara_c.h), one APARA instruction each -- not a GCC extension
        if (FD->getName().starts_with("__builtin_") && !FD->getName().starts_with("__builtin_apara_") &&
            !IsoBuiltins.count(FD->getName().str()))
          ExtAst.push_back({P.Line, P.Col, "unsupported C extension: GCC builtin `" + FD->getName().str() +
                                               "`; APARA accepts ISO C11" + At});
    if (ExtNodes.count(S->getStmtClassName()))
      GnuNodes.push_back({P.Line, P.Col, "unsupported C extension: " + ExtNodes.at(S->getStmtClassName()) +
                                             "; APARA accepts ISO C11" + At});
    else if (auto *U = dyn_cast<UnaryOperator>(S)) {
      if (U->getOpcode() == UO_Extension)
        GnuNodes.push_back({P.Line, P.Col, "unsupported C extension: `__extension__` (GNU); APARA accepts ISO C11" + At});
    } else if (auto *CS = dyn_cast<CaseStmt>(S)) {
      if (CS->getRHS())
        GnuNodes.push_back({P.Line, P.Col, "unsupported C extension: a GNU case range; APARA accepts ISO C11" + At});
    }
    const std::string D6 = " is not supported: APARA has no atomic semantics (D6) [" + P.str() + "]";
    if (auto *E = dyn_cast<Expr>(S))
      typedNode(S, P, E->getType(), S->getStmtClassName());
    if (auto *AE = dyn_cast<AtomicExpr>(S))
      Concurrency.offer(idx(S), "datatype error: `" + AE->getOpAsString().str() + "`" + D6);
    if (auto *DR = dyn_cast<DeclRefExpr>(S))
      if (auto *FD = dyn_cast<FunctionDecl>(DR->getDecl())) {
        StringRef N = FD->getName();
        if (N.starts_with("__sync_") || N.starts_with("__atomic_") || N.starts_with("__c11_atomic_"))
          Concurrency.offer(idx(S), "datatype error: `" + N.str() + "`" + D6);
      }
    if (auto *BO = dyn_cast<BinaryOperator>(S))
      if (BO->isRelationalOp()) {
        auto IsPtr = [&](const Expr *X) {
          auto [Q, DS] = jsonType(X->getType());
          return StringRef(DS.empty() ? Q : DS).rtrim().ends_with("*");
        };
        if (IsPtr(BO->getLHS()) && IsPtr(BO->getRHS()))
          Relational.push_back({idx(S), {BO, P}});
      }
    if (auto *CE = dyn_cast<CastExpr>(S)) {
      if (CE->getCastKind() == CK_PointerToIntegral)
        PtrToInt.offer(idx(S), "a pointer converted to an integer is not supported: on APARA the value is the "
                               "object's data-memory image address, which no reference can check (B29); compare or "
                               "subtract pointers instead [" + P.str() + "]");
      // R17 (2026-11-20, LLVM path): production refuses integer -> pointer in its translator (R17), which the LLVM
      // path does not have; a made-up address has no object behind it (a null pointer constant is CK_NullToPointer)
      if (CE->getCastKind() == CK_IntegralToPointer)
        PtrToInt.offer(idx(S), "an integer converted to a pointer is not supported: the address belongs to no object "
                               "of the program, so APARA's data memory and any reference disagree on what it points "
                               "to (R17) [" + P.str() + "]");
      if (CE->getCastKind() == CK_BitCast && CE->getSubExpr()) {
        auto [DQ, DD] = jsonType(CE->getType());
        auto [SQ, SD] = jsonType(CE->getSubExpr()->getType());
        std::string Dp = pointee(DD.empty() ? DQ : DD), Sp = pointee(SD.empty() ? SQ : SD);
        if (!Dp.empty() && !Sp.empty()) {
          bool Bad = (Dp == "c" && Sp != "c") || (Sp == "c" && Dp != "c" && Dp != "v") ||
                     (Dp[0] == 's' && Sp[0] == 's' && Dp != Sp);
          if (Bad && Dp == "c")
            ByteViewCands.push_back({idx(S), "a pointer conversion from `" + SQ + "` to `" + DQ + "` is not supported: a char "
                                   "view of a non-char object, or a view across widths, has no meaning in APARA's "
                                   "slot memory model, where every scalar is its own 8-byte word (B37) [" + P.str() + "]",
                                     CE, P});
          else if (Bad)
            ByteView.offer(idx(S), "a pointer conversion from `" + SQ + "` to `" + DQ + "` is not supported: a char "
                                   "view of a non-char object, or a view across widths, has no meaning in APARA's "
                                   "slot memory model, where every scalar is its own 8-byte word (B37) [" + P.str() + "]");
        }
      }
    }
    if (isa<GCCAsmStmt, MSAsmStmt>(S))
      AttrErr.push_back({P.Line, P.Col, "inline asm is not supported [" + P.str() + "]"});
    if (auto *DR = dyn_cast<DeclRefExpr>(S))
      if (auto *FD = dyn_cast<FunctionDecl>(DR->getDecl()))
        termination(P, FD->getName());
    if (isa<CStyleCastExpr, CompoundLiteralExpr, VAArgExpr>(S))
      typeAttrs(P, qualType(cast<Expr>(S)->getType()));
    if (auto *U = dyn_cast<UnaryExprOrTypeTraitExpr>(S))
      if (U->isArgumentType())
        typeAttrs(P, qualType(U->getArgumentType()));
    return true;
  }

  void checkerDecl(Decl *D, const Pos &P) {
    if (isa<FileScopeAsmDecl>(D) && AsmFirst.empty())
      AsmFirst = "inline asm is not supported [" + P.str() + "]";
    if (isa<VarDecl, FieldDecl, TypedefDecl, FunctionDecl>(D)) {     // VarDecl covers ParmVarDecl
      std::string TS;
      if (auto *TD = dyn_cast<TypedefDecl>(D))
        TS = qualType(TD->getUnderlyingType());
      else
        TS = qualType(cast<ValueDecl>(D)->getType());
      if (auto *FD = dyn_cast<FunctionDecl>(D)) {
        TS = TS.substr(0, TS.find('('));                // its return type; parameters are ParmVarDecls
        if (FD->getNumParams())
          KeyOverride = idx(FD->getParamDecl(FD->getNumParams() - 1)) + 0.5;
      }
      checkTypeString(D, P, D->getSourceRange(), TS);
      KeyOverride.reset();
    }
    if (auto *FD = dyn_cast<FieldDecl>(D))
      if (FD->isBitField()) {
        KeyOverride = idx(Parent[D]) - 0.5;              // checked at the enclosing record, before members
        std::optional<Pos> At;
        if (FD->getName().empty())
          At = recordPos(dyn_cast<TagDecl>(FD->getDeclContext()));
        fail(D, P, "bit-field `" + (FD->getName().empty() ? std::string("(unnamed)") : FD->getName().str()) +
                       "` is not supported: bit-fields are deferred to a later phase; use a plain integer member and masks",
             At);
        KeyOverride.reset();
      }
    if (auto *RD = dyn_cast<RecordDecl>(D))
      if (RD->isUnion() && RD->isCompleteDefinition())
        checkUnion(RD, P);
    if (auto *ED = dyn_cast<EnumDecl>(D))
      checkEnum(ED, P);
  }
  void checkUnion(RecordDecl *RD, const Pos &P) {
    KeyOverride = idx(RD) - 0.25;
    std::vector<std::pair<std::string, unsigned>> Widths;
    for (FieldDecl *F : RD->fields()) {
      auto W = scalarWidth(qualType(F->getType()));
      if (!W) {
        Pos FP = pos(F->getLocation());
        fail(RD, FP.Valid ? FP : P, "union member `" + F->getName().str() + "` is not a plain scalar (array, struct or "
                                    "union): safe access cannot be established (D8)");
        KeyOverride.reset();
        return;
      }
      Widths.push_back({F->getName().str(), *W});
    }
    std::set<unsigned> Ws;
    for (auto &X : Widths)
      Ws.insert(X.second);
    if (Ws.size() > 1) {
      std::string L;
      for (auto &X : Widths)
        L += (L.empty() ? "" : ", ") + ("`" + X.first + "` " + std::to_string(X.second) + " bytes");
      fail(RD, P, "union members of different widths (" + L + "): reinterpretation across widths is not supported (D8)",
           recordPos(RD));
    }
    KeyOverride.reset();
  }
  void checkEnum(EnumDecl *ED, const Pos &P) {
    const int64_t Lo = -(int64_t(1) << 31), Hi = (int64_t(1) << 31) - 1;
    KeyOverride = idx(ED) - 0.25;
    llvm::APSInt Val(64, false);
    int64_t V = 0;
    for (EnumConstantDecl *E : ED->enumerators()) {
      const Expr *CE = E->getInitExpr();
      while (CE && (isa<ImplicitCastExpr>(CE) || isa<ParenExpr>(CE)))
        CE = isa<ImplicitCastExpr>(CE) ? cast<ImplicitCastExpr>(CE)->getSubExpr() : cast<ParenExpr>(CE)->getSubExpr();
      auto *C = dyn_cast_or_null<ConstantExpr>(CE);
      if (C && C->hasAPValueResult() && C->getAPValueResult().isInt())
        V = C->getAPValueResult().getInt().getExtValue();
      else if (E->getInitExpr()) {
        KeyOverride.reset();
        return;                                      // a value clang did not evaluate here: judged by the compiler
      }
      if (V < Lo || V > Hi) {
        Pos EP = pos(E->getLocation());
        fail(ED, EP.Valid ? EP : P, "enumerator `" + E->getName().str() + "` = " + std::to_string(V) +
                                        " is outside the range of `int` (" + std::to_string(Lo) + ".." +
                                        std::to_string(Hi) + "): an enum is a 32-bit `int` on APARA (C11 6.7.2.2)");
        KeyOverride.reset();
        return;
      }
      ++V;
    }
    KeyOverride.reset();
  }
  void checkerStmt(Stmt *S, const Pos &P) {
    if (isa<GCCAsmStmt, MSAsmStmt>(S) && AsmFirst.empty())
      AsmFirst = "inline asm is not supported [" + P.str() + "]";
    if (isa<StringLiteral>(S))
      Strings.push_back({{P.Line, P.Col, P.str()}, 0});
    if (isa<CStyleCastExpr, CompoundLiteralExpr, VAArgExpr>(S))
      checkTypeString(S, P, S->getSourceRange(), qualType(cast<Expr>(S)->getType()));
    else if (auto *U = dyn_cast<UnaryExprOrTypeTraitExpr>(S)) {
      if (U->isArgumentType())
        checkTypeString(S, P, S->getSourceRange(), qualType(U->getArgumentType()));
    }
    if (isa<CharacterLiteral>(S))
      fail(S, P, std::string(CharLitMsg) + " (`" + tokenText(S->getBeginLoc()) + "`)");
    else if (isa<FloatingLiteral>(S))
      fail(S, P, std::string(FloatLitMsg) + " (`" + tokenText(S->getBeginLoc()) + "`)");
  }
  // _Checker.run's result: asm first, then the LAST string literal, then the first violation in visiting order
  std::string checkerResult() {
    if (!AsmFirst.empty())
      return AsmFirst;
    if (!Strings.empty()) {
      auto M = std::max_element(Strings.begin(), Strings.end(), [](auto &A, auto &B) {
        return std::tie(A.first.Line, A.first.Col) < std::tie(B.first.Line, B.first.Col);
      });
      return std::string(StringMsg) + " [" + M->first.Msg + "]";
    }
    if (Checker.empty())
      return "";
    return std::min_element(Checker.begin(), Checker.end())->Msg;
  }
};

// ---- FE5 (owner 2026-11-18, option B strict): byte-wise copies through char views -------------------------------
// A char view of a non-char object (`(unsigned char *)&x`, `char *d = dst` from a `void *`) is allowed only when
// every byte read through a view is stored, unchanged, through a view, and nothing else touches the view pointers:
//   view values   = an allowed cast, a local char-pointer variable assigned only view values (address never taken),
//                   pointer +/- integer, ++/--, `=` / `+=` / `-=` on such a variable;
//   view uses     = `*v` / `v[i]` (a BYTE LVALUE), pointer arithmetic, comparison or difference of two pointers, the
//                   initialiser / right side of an assignment to a view variable, a discarded value;
//   byte lvalues  = only `B1 = B2;` with both sides byte lvalues (char <-> char conversions keep every bit), the
//                   assignment's value discarded.
// Anything else (a byte value in arithmetic, a comparison, a call argument, a store into a non-view char object, a
// view passed to a function or returned, `?:`) is byte INSPECTION or reconstruction: refused (B37). What this cannot
// prove (the two views of one copy are objects of the same type, the same offset, the whole object) is shown by the
// test driver: it builds the reference little-endian AND big-endian and refuses the program when they differ
// (t1run.sh; APARA programs are closed, so one run is the whole behaviour). The compile reports every allowed view as
// a remark `APARA-FE5 byte copy`.
class ByteTransport {
  ASTContext &Ctx;
  std::set<const CastExpr *> Cands;
  std::set<const VarDecl *> Views;
  std::vector<const DeclRefExpr *> Refs;
  std::vector<std::pair<const VarDecl *, const Expr *>> Assigns;   // every value given to a candidate variable
  std::set<const VarDecl *> AddrTaken;

  static bool charPtr(QualType T) {
    return T->isPointerType() && T->getPointeeType()->isCharType();
  }
  const Stmt *parentOf(const Stmt *S) const {
    auto Ps = Ctx.getParents(*S);
    return Ps.empty() ? nullptr : Ps[0].get<Stmt>();
  }
  const Decl *parentDecl(const Stmt *S) const {
    auto Ps = Ctx.getParents(*S);
    return Ps.empty() ? nullptr : Ps[0].get<Decl>();
  }
  static const Expr *strip(const Expr *E) {     // parens and value-preserving implicit casts of a view value
    while (true) {
      E = E->IgnoreParens();
      auto *IC = dyn_cast<ImplicitCastExpr>(E);
      if (IC && (IC->getCastKind() == CK_NoOp || IC->getCastKind() == CK_LValueToRValue))
        E = IC->getSubExpr();
      else
        return E;
    }
  }
  const VarDecl *viewVarRef(const Expr *E) const {
    if (auto *DR = dyn_cast<DeclRefExpr>(strip(E)))
      if (auto *V = dyn_cast<VarDecl>(DR->getDecl()))
        return Views.count(V) ? V : nullptr;
    return nullptr;
  }

public:
  bool isView(const Expr *E) const {
    E = strip(E);
    if (auto *C = dyn_cast<CastExpr>(E)) {
      if (Cands.count(C))
        return true;
      return false;
    }
    if (viewVarRef(E))
      return true;
    if (auto *B = dyn_cast<BinaryOperator>(E)) {
      if (B->getOpcode() == BO_Add || B->getOpcode() == BO_Sub)
        return (B->getLHS()->getType()->isPointerType() && isView(B->getLHS()) && B->getRHS()->getType()->isIntegerType()) ||
               (B->getOpcode() == BO_Add && B->getRHS()->getType()->isPointerType() && isView(B->getRHS()) &&
                B->getLHS()->getType()->isIntegerType());
      if (B->getOpcode() == BO_Assign || B->getOpcode() == BO_AddAssign || B->getOpcode() == BO_SubAssign)
        return viewVarRef(B->getLHS()) != nullptr;
    }
    if (auto *U = dyn_cast<UnaryOperator>(E))
      if (U->isIncrementDecrementOp())
        return viewVarRef(U->getSubExpr()) != nullptr;
    return false;
  }

private:
  // the value of S is not used: S is a full statement, a for increment, the left of `,`, or cast to void
  bool discarded(const Stmt *S) const {
    const Stmt *P = parentOf(S);
    while (P && isa<ParenExpr>(P)) {
      S = P;
      P = parentOf(P);
    }
    if (!P)
      return false;
    if (isa<CompoundStmt, LabelStmt, SwitchCase>(P))
      return true;
    if (auto *F = dyn_cast<ForStmt>(P))
      return F->getInc() == S || F->getBody() == S || F->getInit() == S;
    if (auto *W = dyn_cast<WhileStmt>(P))
      return W->getBody() == S;
    if (auto *D = dyn_cast<DoStmt>(P))
      return D->getBody() == S;
    if (auto *I = dyn_cast<IfStmt>(P))
      return I->getThen() == S || I->getElse() == S;
    if (auto *B = dyn_cast<BinaryOperator>(P))
      if (B->getOpcode() == BO_Comma)
        return B->getLHS() == S || (B->getRHS() == S && discarded(B));
    if (auto *C = dyn_cast<CStyleCastExpr>(P))
      return C->getCastKind() == CK_ToVoid;
    return false;
  }
  static const Expr *byteLValue(const Expr *E, const ByteTransport &T) {   // `*v` / `v[i]` on a view, or null
    E = E->IgnoreParens();
    if (auto *U = dyn_cast<UnaryOperator>(E))
      if (U->getOpcode() == UO_Deref && T.isView(U->getSubExpr()))
        return E;
    if (auto *A = dyn_cast<ArraySubscriptExpr>(E))
      if (A->getBase()->getType()->isPointerType() && T.isView(A->getBase()))
        return E;
    return nullptr;
  }
  // a byte value read through a view: L-to-R of a byte lvalue, through char <-> char integral conversions
  const Expr *byteRead(const Expr *E) const {
    E = E->IgnoreParens();
    while (auto *IC = dyn_cast<ImplicitCastExpr>(E)) {
      if (IC->getCastKind() == CK_IntegralCast && IC->getType()->isCharType() && IC->getSubExpr()->getType()->isCharType())
        E = IC->getSubExpr()->IgnoreParens();
      else if (IC->getCastKind() == CK_LValueToRValue)
        return byteLValue(IC->getSubExpr(), *this);
      else
        return nullptr;
    }
    return nullptr;
  }
  // `B1 = B2;`: S is the assignment, both sides byte lvalues / reads, value discarded
  bool byteCopy(const BinaryOperator *A) const {
    return A->getOpcode() == BO_Assign && byteLValue(A->getLHS(), *this) && byteRead(A->getRHS()) && discarded(A);
  }
  bool byteUseOK(const Expr *L) const {       // L is a byte lvalue
    const Stmt *S = L, *P = parentOf(L);
    while (P && isa<ParenExpr>(P)) {
      S = P;
      P = parentOf(P);
    }
    if (auto *A = dyn_cast_or_null<BinaryOperator>(P))
      return A->getLHS()->IgnoreParens() == L->IgnoreParens() && byteCopy(A);
    // read: climb the L-to-R and char <-> char casts to the assignment whose right side it is
    while (auto *IC = dyn_cast_or_null<ImplicitCastExpr>(P)) {
      if (!(IC->getCastKind() == CK_LValueToRValue ||
            (IC->getCastKind() == CK_IntegralCast && IC->getType()->isCharType())))
        return false;
      S = P;
      P = parentOf(P);
      while (P && isa<ParenExpr>(P)) {
        S = P;
        P = parentOf(P);
      }
    }
    auto *A = dyn_cast_or_null<BinaryOperator>(P);
    return A && A->getRHS() == S && byteCopy(A);
  }
  // every use of a view value V (a cast or a reference to a view variable)
  bool viewUseOK(const Expr *V) const {
    const Stmt *S = V, *P = parentOf(V);
    while (P) {
      if (isa<ParenExpr>(P)) {
        S = P;
        P = parentOf(P);
        continue;
      }
      if (auto *IC = dyn_cast<ImplicitCastExpr>(P))
        if (IC->getCastKind() == CK_NoOp || IC->getCastKind() == CK_LValueToRValue) {
          S = P;
          P = parentOf(P);
          continue;
        }
      break;
    }
    const Expr *SE = dyn_cast<Expr>(S);
    if (!P) {
      const Decl *D = parentDecl(S);
      auto *VD = dyn_cast_or_null<VarDecl>(D);
      return VD && Views.count(VD);                         // the initialiser of a view variable
    }
    if (auto *U = dyn_cast<UnaryOperator>(P)) {
      if (U->getOpcode() == UO_Deref)
        return byteUseOK(U);
      if (U->isIncrementDecrementOp())
        return discarded(U) || viewUseOK(U);
      return false;                                          // `&v`, `-v`, `!v`
    }
    if (auto *A = dyn_cast<ArraySubscriptExpr>(P))
      return A->getBase()->IgnoreParenImpCasts() == SE->IgnoreParenImpCasts() && byteUseOK(A);
    if (auto *B = dyn_cast<BinaryOperator>(P)) {
      BinaryOperatorKind K = B->getOpcode();
      if (B->isComparisonOp())                               // addresses, not bytes (B31 judges relational ones)
        return B->getLHS()->getType()->isPointerType() && B->getRHS()->getType()->isPointerType();
      if (K == BO_Sub && B->getLHS()->getType()->isPointerType() && B->getRHS()->getType()->isPointerType())
        return true;                                         // a pointer difference: an integer, no byte read
      if ((K == BO_Add || K == BO_Sub) && isView(B))
        return viewUseOK(B);
      if (K == BO_Assign || K == BO_AddAssign || K == BO_SubAssign) {
        if (!viewVarRef(B->getLHS()))
          return false;                                      // stored into something that is not a view variable
        return discarded(B) || viewUseOK(B);
      }
      if (K == BO_Comma)
        return B->getLHS() == S && discarded(S);
      return false;
    }
    if (auto *C = dyn_cast<CStyleCastExpr>(P))
      return C->getCastKind() == CK_ToVoid;
    if (auto *DS = dyn_cast<DeclStmt>(P)) {
      (void)DS;
      const Decl *D = parentDecl(S);
      auto *VD = dyn_cast_or_null<VarDecl>(D);
      return VD && Views.count(VD);
    }
    return discarded(S);
  }

public:
  ByteTransport(ASTContext &C, const std::vector<const CastExpr *> &Cs) : Ctx(C) {
    for (auto *X : Cs)
      Cands.insert(X);
  }
  void collect(const Decl *TU) {
    struct V : RecursiveASTVisitor<V> {
      ByteTransport &T;
      V(ByteTransport &T) : T(T) {}
      bool shouldVisitImplicitCode() const { return true; }
      bool VisitVarDecl(VarDecl *D) {
        if (charPtr(D->getType()) && D->isLocalVarDecl() && !D->isStaticLocal() && !isa<ParmVarDecl>(D)) {
          T.Views.insert(D);
          if (D->getInit())
            T.Assigns.push_back({D, D->getInit()});
        }
        return true;
      }
      bool VisitDeclRefExpr(DeclRefExpr *E) {
        T.Refs.push_back(E);
        return true;
      }
      bool VisitBinaryOperator(BinaryOperator *B) {
        if (B->getOpcode() == BO_Assign)
          if (auto *DR = dyn_cast<DeclRefExpr>(B->getLHS()->IgnoreParens()))
            if (auto *VD = dyn_cast<VarDecl>(DR->getDecl()))
              T.Assigns.push_back({VD, B->getRHS()});
        return true;
      }
      bool VisitUnaryOperator(UnaryOperator *U) {
        if (U->getOpcode() == UO_AddrOf)
          if (auto *DR = dyn_cast<DeclRefExpr>(U->getSubExpr()->IgnoreParens()))
            if (auto *VD = dyn_cast<VarDecl>(DR->getDecl()))
              T.AddrTaken.insert(VD);
        return true;
      }
    } Vis(*this);
    Vis.TraverseDecl(const_cast<Decl *>(TU));
    // a char-pointer variable is a view variable when every value it is given is a view (greatest fixpoint)
    for (auto *X : AddrTaken)
      Views.erase(X);
    for (bool Changed = true; Changed;) {
      Changed = false;
      for (auto &[VD, E] : Assigns)
        if (Views.count(VD) && !isView(E)) {
          Views.erase(VD);
          Changed = true;
        }
    }
    // a variable never given a view value is an ordinary char pointer (its derefs are not views)
    std::set<const VarDecl *> Given;
    for (auto &[VD, E] : Assigns)
      if (Views.count(VD))
        Given.insert(VD);
    for (auto It = Views.begin(); It != Views.end();)
      It = Given.count(*It) ? std::next(It) : Views.erase(It);
  }
  // the reason a candidate cast is not a byte copy, or "" when every use is
  bool ok(const CastExpr *C) const {
    if (!viewUseOK(C))
      return false;
    // every view variable this cast reaches must also be used only as a view (checked for all view variables)
    for (auto *R : Refs)
      if (auto *VD = dyn_cast<VarDecl>(R->getDecl()))
        if (Views.count(VD) && !viewUseOK(R))
          return false;
    return true;
  }
};

// ---- P4: hybrid/ptr_provenance.py (B31), on clang's tree ----------------------------------------------------------
// Root sets: std::nullopt = TOP; elements "D<ptr>" a declaration, "C<ptr>" a compound literal, "P<fid>#<i>" parameter i
// of function fid (symbolic, replaced per call site).
using RootSet = std::optional<std::set<std::string>>;
class Provenance {
  ASTContext &Ctx;
  std::function<std::pair<std::string, std::string>(QualType)> JT;
  std::map<std::string, RootSet> Env, Ret;
  std::map<std::string, const FunctionDecl *> Funcs;
  std::map<std::string, std::vector<std::string>> Params;
  std::set<std::string> Escaped;
  std::vector<std::pair<std::string, const Stmt *>> Assign;     // nullptr expression: an attribute child (TOP)
  std::vector<std::pair<std::string, std::vector<const Expr *>>> Calls;
  std::vector<std::pair<std::string, const Expr *>> Returns;

public:
  static std::string D(const void *P) { return "D" + std::to_string((uintptr_t)P); }
  bool isPtr(QualType T) {
    auto [Q, DS] = JT(T);
    StringRef S = StringRef(DS.empty() ? Q : DS).rtrim();
    return S.ends_with("*");
  }
  bool isPtr(const Expr *E) { return E && isPtr(E->getType()); }
  static const Expr *strip(const Expr *E) {
    while (E) {
      if (auto *P = dyn_cast<ParenExpr>(E)) {
        E = P->getSubExpr();
        continue;
      }
      if (isa<ImplicitCastExpr, CStyleCastExpr>(E)) {
        auto K = cast<CastExpr>(E)->getCastKind();
        if (K == CK_NoOp || K == CK_BitCast || K == CK_LValueToRValue || K == CK_FunctionToPointerDecay) {
          E = cast<CastExpr>(E)->getSubExpr();
          continue;
        }
      }
      break;
    }
    return E;
  }
  static const ValueDecl *declref(const Expr *E) {
    E = strip(E);
    if (auto *DR = dyn_cast_or_null<DeclRefExpr>(E))
      return DR->getDecl();
    return nullptr;
  }
  static std::optional<std::string> callee(const CallExpr *C) {
    auto *E = strip(C->getCallee());
    if (auto *DR = dyn_cast_or_null<DeclRefExpr>(E))
      if (isa<FunctionDecl>(DR->getDecl()))
        return "fn:" + DR->getDecl()->getName().str();
    return std::nullopt;
  }
  static RootSet join(const RootSet &A, const RootSet &B) {
    if (!A || !B)
      return std::nullopt;
    std::set<std::string> R = *A;
    R.insert(B->begin(), B->end());
    return R;
  }

  Provenance(ASTContext &C, std::function<std::pair<std::string, std::string>(QualType)> J, TranslationUnitDecl *TU)
      : Ctx(C), JT(J) {
    collect(TU);
    solve();
  }
  void walkFn(const Stmt *S, const std::string &Fid) {
    if (!S)
      return;
    if (auto *B = dyn_cast<BinaryOperator>(S)) {
      if (B->getOpcode() == BO_Assign && isPtr(B))
        if (auto *VD = declref(B->getLHS()))
          Assign.push_back({D(VD), B->getRHS()});
    } else if (auto *DS = dyn_cast<DeclStmt>(S)) {
      for (auto *Dl : DS->decls())
        if (auto *VD = dyn_cast<VarDecl>(Dl))
          if (!isa<ParmVarDecl>(VD) && isPtr(VD->getType()) && (VD->getInit() || VD->hasAttrs()))
            Assign.push_back({D(VD), VD->getInit()});
    } else if (auto *CE = dyn_cast<CallExpr>(S)) {
      if (auto Cn = callee(CE)) {
        std::vector<const Expr *> Args(CE->arg_begin(), CE->arg_end());
        Calls.push_back({*Cn, Args});
      }
    } else if (auto *RS = dyn_cast<ReturnStmt>(S)) {
      if (RS->getRetValue() && isPtr(RS->getRetValue()))
        Returns.push_back({Fid, RS->getRetValue()});
    }
    for (const Stmt *Ch : S->children())
      walkFn(Ch, Fid);
  }
  void collectDecl(const Decl *Dl) {
    if (auto *FD = dyn_cast<FunctionDecl>(Dl)) {
      if (FD->doesThisDeclarationHaveABody() && FD->getBody()) {
        std::string Fid = "fn:" + FD->getName().str();
        Funcs[Fid] = FD;
        auto &Ps = Params[Fid];
        Ps.clear();
        for (auto *P : FD->parameters())
          Ps.push_back(D(P));
        walkFn(FD->getBody(), Fid);
      }
    } else if (auto *VD = dyn_cast<VarDecl>(Dl)) {
      if (!isa<ParmVarDecl>(VD) && isPtr(VD->getType()) && (VD->getInit() || VD->hasAttrs()))
        Assign.push_back({D(VD), VD->getInit()});
    }
    if (auto *DC = dyn_cast<DeclContext>(Dl))
      for (auto *Ch : DC->decls())
        collectDecl(Ch);
  }
  void escapes(const Stmt *S) {
    if (!S)
      return;
    if (auto *U = dyn_cast<UnaryOperator>(S))
      if (U->getOpcode() == UO_AddrOf)
        if (auto *VD = declref(U->getSubExpr()))
          if (isa<VarDecl>(VD) && isPtr(VD->getType()))
            Escaped.insert(D(VD));
    for (const Stmt *Ch : S->children())
      escapes(Ch);
  }
  void escapesDecl(const Decl *Dl) {
    if (auto *FD = dyn_cast<FunctionDecl>(Dl))
      escapes(FD->getBody());
    if (auto *VD = dyn_cast<VarDecl>(Dl))
      escapes(VD->getInit());
    if (auto *DC = dyn_cast<DeclContext>(Dl))
      for (auto *Ch : DC->decls())
        escapesDecl(Ch);
  }
  void collect(TranslationUnitDecl *TU) {
    collectDecl(TU);
    escapesDecl(TU);
  }
  void solve() {
    for (int Round = 0; Round < 50; ++Round) {
      std::map<std::string, RootSet> NE, NR;
      auto get = [](std::map<std::string, RootSet> &M, const std::string &K) -> RootSet {
        auto I = M.find(K);
        return I == M.end() ? RootSet(std::set<std::string>()) : I->second;
      };
      for (auto &[Dk, E] : Assign)
        NE[Dk] = join(get(NE, Dk), E ? roots(dyn_cast<Expr>(E)) : RootSet());
      for (auto &[Fid, Ps] : Params)
        for (size_t I = 0; I < Ps.size(); ++I)
          NE[Ps[I]] = join(get(NE, Ps[I]), std::set<std::string>{"P" + Fid + "#" + std::to_string(I)});
      for (auto &[Fid, E] : Returns)
        NR[Fid] = join(get(NR, Fid), roots(E));
      for (auto &Dk : Escaped)
        NE[Dk] = std::nullopt;
      bool Changed = NE != Env || NR != Ret;
      Env = NE;
      Ret = NR;
      if (!Changed)
        return;
    }
    for (auto &KV : Env)
      KV.second = std::nullopt;
  }
  RootSet substitute(const RootSet &S, const std::string &Fid, const std::vector<const Expr *> &Args) {
    if (!S)
      return std::nullopt;
    std::set<std::string> Out;
    std::string Pre = "P" + Fid + "#";
    for (auto &X : *S) {
      if (StringRef(X).starts_with(Pre)) {
        size_t I = std::stoul(X.substr(Pre.size()));
        if (I >= Args.size())
          return std::nullopt;
        RootSet R = roots(Args[I]);
        if (!R)
          return std::nullopt;
        Out.insert(R->begin(), R->end());
      } else
        Out.insert(X);
    }
    return Out;
  }
  RootSet roots(const Expr *E) {
    if (!E)
      return std::nullopt;
    if (auto *P = dyn_cast<ParenExpr>(E))
      return roots(P->getSubExpr());
    if (isa<ImplicitCastExpr, CStyleCastExpr>(E)) {
      auto *C = cast<CastExpr>(E);
      switch (C->getCastKind()) {
      case CK_ArrayToPointerDecay:
        return lvalueRoot(C->getSubExpr());
      case CK_NullToPointer:
        return std::set<std::string>();
      case CK_NoOp:
      case CK_BitCast:
        return roots(C->getSubExpr());
      case CK_LValueToRValue:
        return valueRoot(C->getSubExpr());
      default:
        return std::nullopt;
      }
    }
    if (auto *U = dyn_cast<UnaryOperator>(E)) {
      if (U->getOpcode() == UO_AddrOf)
        return lvalueRoot(U->getSubExpr());
      if (U->isIncrementDecrementOp())
        return valueRoot(U->getSubExpr());
      return std::nullopt;
    }
    if (auto *CA = dyn_cast<CompoundAssignOperator>(E)) {
      if (CA->getOpcode() == BO_AddAssign || CA->getOpcode() == BO_SubAssign)
        return valueRoot(CA->getLHS());
      return std::nullopt;
    }
    if (auto *B = dyn_cast<BinaryOperator>(E)) {
      auto Op = B->getOpcode();
      if ((Op == BO_Add || Op == BO_Sub) && isPtr(B))
        return isPtr(B->getLHS()) ? roots(B->getLHS()) : roots(B->getRHS());
      if (Op == BO_Assign || Op == BO_Comma)
        return roots(B->getRHS());
      return std::nullopt;
    }
    if (auto *CO = dyn_cast<ConditionalOperator>(E))
      return join(roots(CO->getTrueExpr()), roots(CO->getFalseExpr()));
    if (auto *CE = dyn_cast<CallExpr>(E)) {
      auto Cn = callee(CE);
      if (Cn && Funcs.count(*Cn)) {
        auto I = Ret.find(*Cn);
        RootSet R = I == Ret.end() ? RootSet(std::set<std::string>()) : I->second;
        std::vector<const Expr *> Args(CE->arg_begin(), CE->arg_end());
        return substitute(R, *Cn, Args);
      }
      return std::nullopt;
    }
    if (auto *IL = dyn_cast<IntegerLiteral>(E))
      if (IL->getValue() == 0)
        return std::set<std::string>();
    return std::nullopt;
  }
  RootSet valueRoot(const Expr *E) {
    E = strip(E);
    if (auto *DR = dyn_cast_or_null<DeclRefExpr>(E))
      if (isa<VarDecl>(DR->getDecl())) {
        auto I = Env.find(D(DR->getDecl()));
        return I == Env.end() ? RootSet(std::set<std::string>()) : I->second;
      }
    return std::nullopt;
  }
  RootSet lvalueRoot(const Expr *E) {
    if (!E)
      return std::nullopt;
    if (isa<ParenExpr>(E))
      return lvalueRoot(cast<ParenExpr>(E)->getSubExpr());
    if (isa<ImplicitCastExpr>(E))
      return lvalueRoot(cast<ImplicitCastExpr>(E)->getSubExpr());
    if (auto *DR = dyn_cast<DeclRefExpr>(E)) {
      if (isa<VarDecl>(DR->getDecl()))
        return std::set<std::string>{D(DR->getDecl())};
      return std::nullopt;
    }
    if (auto *AS = dyn_cast<ArraySubscriptExpr>(E))
      return isPtr(AS->getLHS()) ? roots(AS->getLHS()) : roots(AS->getRHS());
    if (auto *ME = dyn_cast<MemberExpr>(E))
      return ME->isArrow() ? roots(ME->getBase()) : lvalueRoot(ME->getBase());
    if (auto *U = dyn_cast<UnaryOperator>(E))
      if (U->getOpcode() == UO_Deref)
        return roots(U->getSubExpr());
    if (isa<CompoundLiteralExpr>(E))
      return std::set<std::string>{"C" + std::to_string((uintptr_t)E)};
    return std::nullopt;
  }
  static std::set<std::string> markers(const std::set<std::string> &S) {
    std::set<std::string> M;
    for (auto &X : S)
      if (!X.empty() && X[0] == 'P')
        M.insert(X);
    return M;
  }
  bool sameObject(const RootSet &A, const RootSet &B, int Depth = 6) {
    if (!A || !B || Depth == 0)
      return false;
    auto Ms = markers(*A);
    auto MB = markers(*B);
    Ms.insert(MB.begin(), MB.end());
    if (Ms.empty())
      return A->size() == 1 && *A == *B;
    std::set<std::string> Fids;
    for (auto &M : Ms)
      Fids.insert(M.substr(1, M.rfind('#') - 1));
    if (Fids.size() != 1)
      return false;
    std::string Fid = *Fids.begin();
    if (Fid == "fn:main")
      return false;
    for (auto &[Cn, Args] : Calls)
      if (Cn == Fid && !sameObject(substitute(A, Fid, Args), substitute(B, Fid, Args), Depth - 1))
        return false;
    return true;
  }
};

// one source line of a file (production reads the program's file from disk)
std::string sourceLine(const std::string &Path, unsigned Line) {
  auto B = llvm::MemoryBuffer::getFile(Path);
  if (!B)
    return "";
  SmallVector<StringRef, 0> Ls;
  (*B)->getBuffer().split(Ls, '\n');
  return Line >= 1 && Line <= Ls.size() ? Ls[Line - 1].str() : "";
}

class PolicyConsumer : public ASTConsumer {
  CompilerInstance &CI;
  Capture *Cap;

public:
  PolicyConsumer(CompilerInstance &CI, Capture *C) : CI(CI), Cap(C) {}
  // policy_ast._specifier_error: clang's "cannot combine with previous ... declaration specifier", named as the
  // written specifier run around clang's position (word tokens of the line, as production)
  std::string specifierError(Policy &P) {
    static llvm::Regex RE("^cannot combine with previous '[^']+' declaration specifier");
    for (auto &R : Cap->Recs) {
      if (!RE.match(R.Msg))
        continue;
      Pos Q;
      Q.File = R.File; Q.Line = R.Line; Q.Col = R.Col; Q.Valid = true;
      if (!P.own(Q))
        continue;
      std::string Text = sourceLine(R.File, R.Line);
      std::vector<std::pair<size_t, std::string>> Toks;
      for (size_t I = 0; I < Text.size();) {
        if (isWordStart(Text[I])) {
          size_t J = I + 1;
          while (J < Text.size() && isWordChar(Text[J]))
            ++J;
          Toks.push_back({I, Text.substr(I, J - I)});
          I = J;
        } else
          ++I;
      }
      int K = -1;
      for (size_t T = 0; T < Toks.size(); ++T)
        if (Toks[T].first <= R.Col - 1 && R.Col - 1 < Toks[T].first + Toks[T].second.size())
          K = T;
      if (K < 0 || !Spec.count(Toks[K].second))
        continue;
      auto SQ = [&](const std::string &W) { return Spec.count(W) || Qual.count(W); };
      int A = K, B = K;
      while (A > 0 && SQ(Toks[A - 1].second))
        --A;
      while (B + 1 < (int)Toks.size() && SQ(Toks[B + 1].second))
        ++B;
      std::vector<std::string> W;
      size_t First = std::string::npos;
      for (int T = A; T <= B; ++T)
        if (!Qual.count(Toks[T].second)) {
          W.push_back(Toks[T].second);
          if (First == std::string::npos)
            First = Toks[T].first;
        }
      return "datatype error: `" + join(W) + "` is not a supported type (unknown or invalid type specifiers) [" +
             R.File + ":" + std::to_string(R.Line) + ":" + std::to_string(First + 1) + "]";
    }
    return "";
  }
  // policy_ast._extension_error: clang's extension diagnostics + the tree rules, the first in source order
  std::string extensionError(Policy &P) {
    std::vector<Found> F = P.ExtAst;
    for (auto &R : Cap->Recs) {
      Pos Q;
      Q.File = R.File; Q.Line = R.Line; Q.Col = R.Col; Q.Valid = true;
      if (R.Flag.empty() || !P.own(Q) || ExtensionAllowed.count(R.Flag))
        continue;
      StringRef Fl(R.Flag);
      if (!(Fl.starts_with("gnu") || Fl == "language-extension-token" || Fl == "zero-length-array" ||
            Fl == "c23-extensions" || Fl == "c2x-extensions" || Fl == "pointer-arith" || Fl.starts_with("microsoft")))
        continue;
      std::string What = R.Msg;
      if (What == "extension used") {
        std::string L = sourceLine(R.File, R.Line);
        if (R.Col >= 1 && R.Col - 1 < L.size() && isWordStart(L[R.Col - 1])) {
          size_t J = R.Col;
          while (J < L.size() && isWordChar(L[J]))
            ++J;
          What = "extension keyword `" + L.substr(R.Col - 1, J - R.Col + 1) + "`";
        }
      }
      F.push_back({R.Line, R.Col, "unsupported C extension: " + What + " (" + R.Flag + "); APARA accepts ISO C11 [" +
                                      Q.str() + "]"});
    }
    return F.empty() ? "" : std::min_element(F.begin(), F.end())->Msg;
  }
  void HandleTranslationUnit(ASTContext &Ctx) override {
    // Checked also after a clang error (the tree is clang's recovered tree): production runs this check BEFORE
    // compiling, on its own clang run, so a refusal takes precedence over a later compile error. The driver
    // reports `REFUSED:` when both are printed.
    Policy P(Ctx, CI.getHeaderSearchOpts().ResourceDir);
    P.TraverseDecl(Ctx.getTranslationUnitDecl());     // pass 1: preorder numbers, parents, typedefs
    P.Numbering = false;
    P.TraverseDecl(Ctx.getTranslationUnitDecl());     // pass 2: the rules
    std::string Msg;
    for (auto *L : {&P.Term, &P.AttrErr})
      if (!L->empty()) {
        Msg = std::min_element(L->begin(), L->end())->Msg;
        break;
      }
    if (Msg.empty())
      Msg = P.checkerResult();
    // FE5: candidate char views are refused unless every one is a byte-wise copy (ByteTransport)
    std::vector<Pos> Allowed;
    if (!P.ByteViewCands.empty()) {
      std::vector<const CastExpr *> Cs;
      for (auto &C : P.ByteViewCands)
        Cs.push_back(C.Cast);
      ByteTransport BT(Ctx, Cs);
      BT.collect(Ctx.getTranslationUnitDecl());
      for (auto &C : P.ByteViewCands) {
        if (BT.ok(C.Cast))
          Allowed.push_back(C.At);
        else
          P.ByteView.offer(C.Key, C.Msg);
      }
    }
    for (auto *F : {&P.FloatErr, &P.Concurrency, &P.PtrToInt, &P.ByteView})
      if (Msg.empty() && !F->Msg.empty())
        Msg = F->Msg;
    if (Msg.empty() && !P.Relational.empty()) {
      std::sort(P.Relational.begin(), P.Relational.end(), [](auto &A, auto &B) { return A.first < B.first; });
      Provenance Pv(Ctx, [&P](QualType T) { return P.jsonType(T); }, Ctx.getTranslationUnitDecl());
      for (auto &R : P.Relational) {
        const BinaryOperator *BO = R.second.first;
        RootSet A = Pv.roots(BO->getLHS()), B = Pv.roots(BO->getRHS());
        if (Pv.sameObject(A, B))
          continue;
        bool Disjoint = A && B && !A->empty() && !B->empty() &&
                        std::none_of(A->begin(), A->end(), [&](const std::string &X) { return B->count(X); });
        std::string Why = (!A || !B) ? "one side has no known object"
                          : Disjoint ? "they point into different objects"
                                     : "one side may point into more than one object";
        Msg = "a relational comparison (`" + BO->getOpcodeStr().str() + "`) of pointers that are not provably into "
              "the same object is not supported: " + Why + "; C defines `<` `>` `<=` `>=` on pointers only within "
              "one object (C11 6.5.8p5) and the order of different objects differs between compilers (B31) [" +
              R.second.second.str() + "]";
        break;
      }
    }
    if (Msg.empty())
      Msg = specifierError(P);
    if (Msg.empty())
      Msg = extensionError(P);
    if (Msg.empty() && !P.GnuNodes.empty())
      Msg = std::min_element(P.GnuNodes.begin(), P.GnuNodes.end())->Msg;
    if (Msg.empty()) {
      DiagnosticsEngine &DE = CI.getDiagnostics();
      for (auto &A : Allowed)
        DE.Report(DE.getCustomDiagID(DiagnosticsEngine::Remark, "APARA-FE5 byte copy through a char view [%0]: "
                                     "byte-order independence is shown by the little/big-endian references"))
            << A.str();
      return;
    }
    DiagnosticsEngine &DE = CI.getDiagnostics();
    DE.Report(DE.getCustomDiagID(DiagnosticsEngine::Error, "REFUSED: %0")) << Msg;
  }
};

class PolicyAction : public PluginASTAction {
  bool Off = false;            // -Xclang -plugin-arg-apara-policy -Xclang test-only-off: back-end tests only

protected:
  std::unique_ptr<ASTConsumer> CreateASTConsumer(CompilerInstance &CI, StringRef) override {
    if (Off)
      return std::make_unique<ASTConsumer>();
    // capture clang's diagnostics for the specifier and extension rules (production read them from clang's
    // stderr, with policy_ast.EXTENSION_WARNINGS enabled); the extension groups are turned on as remarks that are
    // recorded but not shown, unless the command line already made them warnings or errors
    DiagnosticsEngine &DE = CI.getDiagnostics();
    bool Owns = DE.ownsClient();
    DiagnosticConsumer *Old = DE.getClient();
    std::unique_ptr<DiagnosticConsumer> Taken = Owns ? DE.takeClient() : nullptr;
    auto *Cap = new Capture(Old, std::move(Taken));
    for (const char *G : ExtensionGroups) {
      SmallVector<diag::kind, 64> IDs;
      if (DE.getDiagnosticIDs()->getDiagnosticsInGroup(diag::Flavor::WarningOrError, G, IDs))
        continue;
      for (diag::kind ID : IDs) {
        if (DE.getDiagnosticLevel(ID, SourceLocation()) != DiagnosticsEngine::Ignored)
          continue;
        DE.setSeverity(ID, diag::Severity::Remark, SourceLocation());
        Cap->Swallow.insert(ID);
      }
    }
    DE.setClient(Cap, /*ShouldOwnClient=*/true);
    return std::make_unique<PolicyConsumer>(CI, Cap);
  }
  bool ParseArgs(const CompilerInstance &, const std::vector<std::string> &Args) override {
    for (auto &A : Args)
      if (A == "test-only-off")
        Off = true;
    return true;
  }
  ActionType getActionType() override { return AddBeforeMainAction; }
};

} // namespace

static FrontendPluginRegistry::Add<PolicyAction> X("apara-policy", "APARA C subset check (production's rules)");
