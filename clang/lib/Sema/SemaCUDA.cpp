// APARA wash (2026-12-07): CUDA removed (APARA wash). Only the entry points remain, as stubs.
#include "clang/AST/ASTContext.h"
#include "clang/AST/Decl.h"
#include "clang/AST/ExprCXX.h"
#include "clang/Basic/Cuda.h"
#include "clang/Basic/TargetInfo.h"
#include "clang/Lex/Preprocessor.h"
#include "clang/Sema/Lookup.h"
#include "clang/Sema/ScopeInfo.h"
#include "clang/Sema/Sema.h"
#include "clang/Sema/SemaDiagnostic.h"
#include "clang/Sema/SemaInternal.h"
#include "clang/Sema/Template.h"
#include "llvm/ADT/SmallVector.h"
#include <optional>
using namespace clang;

void Sema::PushForceCUDAHostDevice() {
  llvm_unreachable("CUDA removed (APARA wash)");
}

bool Sema::PopForceCUDAHostDevice() {
  llvm_unreachable("CUDA removed (APARA wash)");
}

ExprResult Sema::ActOnCUDAExecConfigExpr(Scope *S, SourceLocation LLLLoc,
                                         MultiExprArg ExecConfig,
                                         SourceLocation GGGLoc) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

Sema::CUDAFunctionTarget
Sema::IdentifyCUDATarget(const ParsedAttributesView &Attrs) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

Sema::CUDAFunctionTarget Sema::IdentifyCUDATarget(const FunctionDecl *D,
                                                  bool IgnoreImplicitHDAttr) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

Sema::CUDAVariableTarget Sema::IdentifyCUDATarget(const VarDecl *Var) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

Sema::CUDAFunctionPreference
Sema::IdentifyCUDAPreference(const FunctionDecl *Caller,
                             const FunctionDecl *Callee) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

bool Sema::isCUDAImplicitHostDeviceFunction(const FunctionDecl *D) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

void Sema::EraseUnwantedCUDAMatches(
    const FunctionDecl *Caller,
    SmallVectorImpl<std::pair<DeclAccessPair, FunctionDecl *>> &Matches) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

bool Sema::inferCUDATargetForImplicitSpecialMember(CXXRecordDecl *ClassDecl,
                                                   CXXSpecialMember CSM,
                                                   CXXMethodDecl *MemberDecl,
                                                   bool ConstRHS,
                                                   bool Diagnose) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

bool Sema::isEmptyCudaConstructor(SourceLocation Loc, CXXConstructorDecl *CD) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

bool Sema::isEmptyCudaDestructor(SourceLocation Loc, CXXDestructorDecl *DD) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

void Sema::checkAllowedCUDAInitializer(VarDecl *VD) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

void Sema::CUDARecordImplicitHostDeviceFuncUsedByDevice(
    const FunctionDecl *Callee) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

void Sema::maybeAddCUDAHostDeviceAttrs(FunctionDecl *NewD,
                                       const LookupResult &Previous) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

void Sema::MaybeAddCUDAConstantAttr(VarDecl *VD) {
  // APARA wash: called for every variable; nothing to do without CUDA.
  (void)VD;
}

Sema::SemaDiagnosticBuilder Sema::CUDADiagIfDeviceCode(SourceLocation Loc,
                                                       unsigned DiagID) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

Sema::SemaDiagnosticBuilder Sema::CUDADiagIfHostCode(SourceLocation Loc,
                                                     unsigned DiagID) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

bool Sema::CheckCUDACall(SourceLocation Loc, FunctionDecl *Callee) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

void Sema::CUDACheckLambdaCapture(CXXMethodDecl *Callee,
                                  const sema::Capture &Capture) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

void Sema::CUDASetLambdaAttrs(CXXMethodDecl *Method) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

void Sema::checkCUDATargetOverload(FunctionDecl *NewFD,
                                   const LookupResult &Previous) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

void Sema::inheritCUDATargetAttrs(FunctionDecl *FD,
                                  const FunctionTemplateDecl &TD) {
  llvm_unreachable("CUDA removed (APARA wash)");
}

std::string Sema::getCudaConfigureFuncName() const {
  llvm_unreachable("CUDA removed (APARA wash)");
}
