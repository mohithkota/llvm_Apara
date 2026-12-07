// APARA wash (2026-12-07): OpenACC removed (APARA wash). Only the entry points remain, as stubs.
#include "clang/Basic/OpenACCKinds.h"
#include "clang/Parse/ParseDiagnostic.h"
#include "clang/Parse/Parser.h"
#include "clang/Parse/RAIIObjectsForParser.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/ADT/StringSwitch.h"
using namespace clang;
using namespace llvm;

void Parser::ParseOpenACCClauseList(OpenACCDirectiveKind DirKind) {
  llvm_unreachable("OpenACC removed (APARA wash)");
}

ExprResult Parser::ParseOpenACCIntExpr() {
  llvm_unreachable("OpenACC removed (APARA wash)");
}

bool Parser::ParseOpenACCClauseVarList(OpenACCClauseKind Kind) {
  llvm_unreachable("OpenACC removed (APARA wash)");
}

bool Parser::ParseOpenACCDeviceTypeList() {
  llvm_unreachable("OpenACC removed (APARA wash)");
}

bool Parser::ParseOpenACCClause(OpenACCDirectiveKind DirKind) {
  llvm_unreachable("OpenACC removed (APARA wash)");
}

bool Parser::ParseOpenACCClauseParams(OpenACCDirectiveKind DirKind,
                                      OpenACCClauseKind Kind) {
  llvm_unreachable("OpenACC removed (APARA wash)");
}

bool Parser::ParseOpenACCWaitArgument() {
  llvm_unreachable("OpenACC removed (APARA wash)");
}

ExprResult Parser::ParseOpenACCIDExpression() {
  llvm_unreachable("OpenACC removed (APARA wash)");
}

ExprResult Parser::ParseOpenACCBindClauseArgument() {
  llvm_unreachable("OpenACC removed (APARA wash)");
}

bool Parser::ParseOpenACCVar() {
  llvm_unreachable("OpenACC removed (APARA wash)");
}

void Parser::ParseOpenACCCacheVarList() {
  llvm_unreachable("OpenACC removed (APARA wash)");
}

void Parser::ParseOpenACCDirective() {
  llvm_unreachable("OpenACC removed (APARA wash)");
}

Parser::DeclGroupPtrTy Parser::ParseOpenACCDirectiveDecl() {
  llvm_unreachable("OpenACC removed (APARA wash)");
}

StmtResult Parser::ParseOpenACCDirectiveStmt() {
  llvm_unreachable("OpenACC removed (APARA wash)");
}
