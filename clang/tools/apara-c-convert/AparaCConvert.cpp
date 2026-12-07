//===- AparaCConvert.cpp - plain C -> APARA-C (ap_* macros), clang tool ---------------------------------------===//
// Branch apara-c-macros-20261205 (owner 2026-12-05): the algorithm stays C (loops, ifs, calls); the operations become
// APARA-C names ap_<op>_<type> (clang/lib/Headers/apara_c.h), each exactly one APARA instruction.
//   usage: apara-c-convert IN.c -o OUT.c [--rules=A] -- --target=apara -O2
// Rule A (every program): integer arithmetic / bitwise / shifts -> ap_<op>_<t>; array element reads -> ap_ld_<t>;
// integer -> integer casts -> ap_cast_<d>_from_<s>; side-effect-free integer `c ? x : y` -> ap_cmov_ne_<t>.
// Every rewrite keeps C's value: operands are evaluated once, in the same order; results are cast back to the C type
// of the expression (wrap = C's conversion; a C signed overflow was undefined anyway). Refused (left as C): floats
// (APARA C subset), pointers, side effects inside a rewritten operand where order could change, compound assigns.
//===-----------------------------------------------------------------------------------------------------------===//
#include "clang/AST/ASTConsumer.h"
#include "clang/AST/ASTContext.h"
#include "clang/AST/RecursiveASTVisitor.h"
#include "clang/Frontend/CompilerInstance.h"
#include "clang/Frontend/FrontendAction.h"
#include "clang/Lex/Lexer.h"
#include "clang/Rewrite/Core/Rewriter.h"
#include "clang/Tooling/CommonOptionsParser.h"
#include "clang/Tooling/Tooling.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/raw_ostream.h"
#include <map>

using namespace clang;
using namespace clang::tooling;
static llvm::cl::OptionCategory Cat("apara-c-convert");
static llvm::cl::opt<std::string> OutFile("o", llvm::cl::desc("output file"), llvm::cl::cat(Cat));
static llvm::cl::opt<std::string> Rules("rules", llvm::cl::init("A"), llvm::cl::desc("comma list of rules"), llvm::cl::cat(Cat));
static std::map<std::string, unsigned> Stats;

// APARA type tag of an integer C type: i8..i64 / u8..u64 (64-bit registers; narrower C types promote first)
static std::string tag(QualType T, ASTContext &C) {
  T = T.getCanonicalType().getUnqualifiedType();
  if (!T->isIntegerType() || T->isBooleanType() || T->isEnumeralType()) return "";
  uint64_t W = C.getTypeSize(T);
  if (W != 8 && W != 16 && W != 32 && W != 64) return "";
  return (T->isUnsignedIntegerType() ? "u" : "i") + std::to_string(W);
}

class Conv : public RecursiveASTVisitor<Conv> {
  ASTContext &C; Rewriter &R; bool RuleA;
  // file text of an expression: macro uses (e.g. a size constant W) map to their spelling in the file; an expression
  // that does not map to one clean file range (inside a macro body / argument) is left as C
  CharSourceRange fr(const Expr *E) {
    return Lexer::makeFileCharRange(CharSourceRange::getTokenRange(E->getSourceRange()), C.getSourceManager(),
                                    C.getLangOpts());
  }
  std::string text(const Expr *E) { return R.getRewrittenText(fr(E)); }
  bool ok(const Expr *E) {
    CharSourceRange F = fr(E);
    return F.isValid() && C.getSourceManager().isWrittenInMainFile(F.getBegin());
  }
  bool pure(const Expr *E) { return !E->HasSideEffects(C); }
  // constant expressions stay C: array sizes, case labels, static initializers must remain constant expressions
  bool konst(const Expr *E) { return E->isValueDependent() || E->isEvaluatable(C); }
  void wrap(const Expr *E, const std::string &New, const char *Rule) {
    R.ReplaceText(fr(E), New); Stats[Rule]++;
  }
public:
  Conv(ASTContext &C, Rewriter &R) : C(C), R(R), RuleA(Rules.find('A') != std::string::npos) {}
  bool shouldTraversePostOrder() const { return true; }   // children first: operands are already converted
  bool VisitBinaryOperator(BinaryOperator *B) {
    if (!RuleA || !ok(B) || konst(B)) return true;
    static const std::map<BinaryOperatorKind, const char *> Op = {
        {BO_Add, "add"}, {BO_Sub, "sub"}, {BO_Mul, "mul"}, {BO_Div, "div"}, {BO_And, "and"}, {BO_Or, "or"},
        {BO_Xor, "xor"}, {BO_Shl, "shl"}, {BO_Shr, "shr"}};
    auto It = Op.find(B->getOpcode());
    if (It == Op.end()) return true;
    std::string T = tag(B->getType(), C);
    if (T.empty() || tag(B->getLHS()->getType(), C) != T) return true;
    // operand evaluation order in a call is unspecified: both operands must be free of side effects
    if (!pure(B->getLHS()) || !pure(B->getRHS())) { Stats["A refused: side effects"]++; return true; }
    std::string CT = B->getType().getCanonicalType().getUnqualifiedType().getAsString();
    wrap(B, "((" + CT + ")ap_" + It->second + "_" + T + "((ap_word)(" + text(B->getLHS()) + "), (ap_word)(" +
            text(B->getRHS()) + ")))", "A arith");
    return true;
  }
  bool VisitImplicitCastExpr(ImplicitCastExpr *I) {
    // an array element read: lvalue-to-rvalue of a[i] with an integer element type
    if (!RuleA || I->getCastKind() != CK_LValueToRValue) return true;
    auto *A = dyn_cast<ArraySubscriptExpr>(I->getSubExpr()->IgnoreParens());
    if (!A || !ok(A)) return true;
    std::string T = tag(A->getType(), C);
    if (T.empty() || A->getType().isVolatileQualified()) return true;
    if (!pure(A)) { Stats["A refused: side effects"]++; return true; }
    std::string CT = A->getType().getCanonicalType().getUnqualifiedType().getAsString();
    wrap(A, "((" + CT + ")ap_ld_" + T + "(&(" + text(A) + ")))", "A load");
    return true;
  }
  bool VisitCStyleCastExpr(CStyleCastExpr *X) {
    if (!RuleA || !ok(X) || konst(X)) return true;
    std::string D = tag(X->getType(), C), S = tag(X->getSubExpr()->getType(), C);
    if (D.empty() || S.empty() || D == S || X->getCastKind() != CK_IntegralCast) return true;
    if (!pure(X->getSubExpr())) return true;
    // C narrows to the DESTINATION; $cast keeps the SOURCE extension (ISA 1 #23): narrowing = cast from the dest type
    std::string CT = X->getType().getCanonicalType().getUnqualifiedType().getAsString();
    unsigned WD = std::stoi(D.substr(1)), WS = std::stoi(S.substr(1));
    std::string From = WD < WS ? D : S;                 // narrowing: the low bits, extended per the destination type
    wrap(X, "((" + CT + ")ap_cast_i64_from_" + From + "((ap_word)(" + text(X->getSubExpr()) + ")))", "A cast");
    return true;
  }
  bool VisitConditionalOperator(ConditionalOperator *Q) {
    if (!RuleA || !ok(Q) || konst(Q)) return true;
    std::string T = tag(Q->getType(), C);
    if (T.empty() || !pure(Q->getCond()) || !pure(Q->getTrueExpr()) || !pure(Q->getFalseExpr())) return true;
    // both arms are evaluated: only when neither can trap (no division, no memory read that the condition guards)
    for (const Expr *E : {Q->getTrueExpr(), Q->getFalseExpr()})
      if (!isa<DeclRefExpr>(E->IgnoreParenImpCasts()) && !isa<IntegerLiteral>(E->IgnoreParenImpCasts())) return true;
    std::string CT = Q->getType().getCanonicalType().getUnqualifiedType().getAsString();
    wrap(Q, "((" + CT + ")ap_cmov_ne_i64((ap_word)((" + text(Q->getCond()) + ") != 0), (ap_word)(" +
            text(Q->getTrueExpr()) + "), (ap_word)(" + text(Q->getFalseExpr()) + ")))", "A select");
    return true;
  }
};

class Consumer : public ASTConsumer {
  Rewriter &R;
public:
  Consumer(Rewriter &R) : R(R) {}
  void HandleTranslationUnit(ASTContext &C) override { Conv V(C, R); V.TraverseDecl(C.getTranslationUnitDecl()); }
};
class Action : public ASTFrontendAction {
  Rewriter R;
public:
  std::unique_ptr<ASTConsumer> CreateASTConsumer(CompilerInstance &CI, StringRef) override {
    R.setSourceMgr(CI.getSourceManager(), CI.getLangOpts());
    return std::make_unique<Consumer>(R);
  }
  void EndSourceFileAction() override {
    SourceManager &SM = R.getSourceMgr();
    std::string Out;
    llvm::raw_string_ostream OS(Out);
    OS << "#include <apara_c.h>   /* converted by apara-c-convert (rules " << Rules << ") */\n";
    R.getEditBuffer(SM.getMainFileID()).write(OS);
    OS.flush();
    std::error_code EC;
    llvm::raw_fd_ostream F(OutFile.empty() ? std::string("-") : std::string(OutFile), EC);
    F << Out;
    for (auto &S : Stats) llvm::errs() << "apara-c-convert: " << S.first << " " << S.second << "\n";
  }
};

int main(int argc, const char **argv) {
  auto P = CommonOptionsParser::create(argc, argv, Cat);
  if (!P) { llvm::errs() << P.takeError(); return 1; }
  ClangTool Tool(P->getCompilations(), P->getSourcePathList());
  return Tool.run(newFrontendActionFactory<Action>().get());
}
