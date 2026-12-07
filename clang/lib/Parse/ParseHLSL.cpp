// APARA wash (2026-12-07): HLSL removed (APARA wash). Only the entry points remain, as stubs.
#include "clang/AST/Attr.h"
#include "clang/Basic/AttributeCommonInfo.h"
#include "clang/Parse/ParseDiagnostic.h"
#include "clang/Parse/Parser.h"
#include "clang/Parse/RAIIObjectsForParser.h"
using namespace clang;

Decl *Parser::ParseHLSLBuffer(SourceLocation &DeclEnd) {
  llvm_unreachable("HLSL removed (APARA wash)");
}

void Parser::ParseHLSLSemantics(ParsedAttributes &Attrs,
                                SourceLocation *EndLoc) {
  llvm_unreachable("HLSL removed (APARA wash)");
}
