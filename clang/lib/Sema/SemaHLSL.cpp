// APARA wash (2026-12-07): HLSL removed (APARA wash). Only the entry points remain, as stubs.
#include "clang/Sema/Sema.h"
using namespace clang;

Decl *Sema::ActOnStartHLSLBuffer(Scope *BufferScope, bool CBuffer,
                                 SourceLocation KwLoc, IdentifierInfo *Ident,
                                 SourceLocation IdentLoc,
                                 SourceLocation LBrace) {
  llvm_unreachable("HLSL removed (APARA wash)");
}

void Sema::ActOnFinishHLSLBuffer(Decl *Dcl, SourceLocation RBrace) {
  llvm_unreachable("HLSL removed (APARA wash)");
}
