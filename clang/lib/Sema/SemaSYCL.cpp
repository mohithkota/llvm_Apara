// APARA wash (2026-12-07): SYCL removed (APARA wash). Only the entry points remain, as stubs.
#include "clang/AST/Mangle.h"
#include "clang/Sema/Sema.h"
#include "clang/Sema/SemaDiagnostic.h"
using namespace clang;

Sema::SemaDiagnosticBuilder Sema::SYCLDiagIfDeviceCode(SourceLocation Loc,
                                                       unsigned DiagID) {
  llvm_unreachable("SYCL removed (APARA wash)");
}

void Sema::deepTypeCheckForSYCLDevice(SourceLocation UsedAt,
                                      llvm::DenseSet<QualType> Visited,
                                      ValueDecl *DeclToCheck) {
  llvm_unreachable("SYCL removed (APARA wash)");
}
