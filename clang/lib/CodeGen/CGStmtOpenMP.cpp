// APARA wash (2026-12-07): OpenMP removed (APARA wash). Only the entry points remain, as stubs.
#include "CGCleanup.h"
#include "CodeGenFunction.h"
#include "CodeGenModule.h"
#include "TargetInfo.h"
#include "clang/AST/ASTContext.h"
#include "clang/AST/Attr.h"
#include "clang/AST/DeclOpenMP.h"
#include "clang/AST/OpenMPClause.h"
#include "clang/AST/Stmt.h"
#include "clang/AST/StmtOpenMP.h"
#include "clang/AST/StmtVisitor.h"
#include "clang/Basic/OpenMPKinds.h"
#include "clang/Basic/PrettyStackTrace.h"
#include "llvm/ADT/SmallSet.h"
#include "llvm/BinaryFormat/Dwarf.h"
#include "llvm/Frontend/OpenMP/OMPConstants.h"
#include "llvm/Frontend/OpenMP/OMPIRBuilder.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/DebugInfoMetadata.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/Metadata.h"
#include "llvm/Support/AtomicOrdering.h"
#include <optional>
using namespace clang;
using namespace CodeGen;
using namespace llvm::omp;

LValue CodeGenFunction::EmitOMPSharedLValue(const Expr *E) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

// Generic helper (not OpenMP specific), kept as is.
llvm::Value *CodeGenFunction::getTypeSize(QualType Ty) {
  ASTContext &C = getContext();
  llvm::Value *Size = nullptr;
  auto SizeInChars = C.getTypeSizeInChars(Ty);
  if (SizeInChars.isZero()) {
    // getTypeSizeInChars() returns 0 for a VLA.
    while (const VariableArrayType *VAT = C.getAsVariableArrayType(Ty)) {
      VlaSizePair VlaSize = getVLASize(VAT);
      Ty = VlaSize.Type;
      Size =
          Size ? Builder.CreateNUWMul(Size, VlaSize.NumElts) : VlaSize.NumElts;
    }
    SizeInChars = C.getTypeSizeInChars(Ty);
    if (SizeInChars.isZero())
      return llvm::ConstantInt::get(SizeTy, /*V=*/0);
    return Builder.CreateNUWMul(Size, CGM.getSize(SizeInChars));
  }
  return CGM.getSize(SizeInChars);
}

void CodeGenFunction::GenerateOpenMPCapturedVars(
    const CapturedStmt &S, SmallVectorImpl<llvm::Value *> &CapturedVars) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

llvm::Function *
CodeGenFunction::GenerateOpenMPCapturedStmtFunction(const CapturedStmt &S,
                                                    SourceLocation Loc) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPAggregateAssign(
    Address DestAddr, Address SrcAddr, QualType OriginalType,
    const llvm::function_ref<void(Address, Address)> CopyGen) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPCopy(QualType OriginalType, Address DestAddr,
                                  Address SrcAddr, const VarDecl *DestVD,
                                  const VarDecl *SrcVD, const Expr *Copy) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

bool CodeGenFunction::EmitOMPFirstprivateClause(const OMPExecutableDirective &D,
                                                OMPPrivateScope &PrivateScope) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPPrivateClause(
    const OMPExecutableDirective &D,
    CodeGenFunction::OMPPrivateScope &PrivateScope) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

bool CodeGenFunction::EmitOMPCopyinClause(const OMPExecutableDirective &D) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

bool CodeGenFunction::EmitOMPLastprivateClauseInit(
    const OMPExecutableDirective &D, OMPPrivateScope &PrivateScope) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPLastprivateClauseFinal(
    const OMPExecutableDirective &D, bool NoFinals,
    llvm::Value *IsLastIterCond) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPReductionClauseInit(
    const OMPExecutableDirective &D,
    CodeGenFunction::OMPPrivateScope &PrivateScope, bool ForInscan) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPReductionClauseFinal(
    const OMPExecutableDirective &D, const OpenMPDirectiveKind ReductionKind) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

Address CodeGenFunction::OMPBuilderCBHelpers::getAddressOfLocalVariable(
    CodeGenFunction &CGF, const VarDecl *VD) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

Address CodeGenFunction::OMPBuilderCBHelpers::getAddrOfThreadPrivate(
    CodeGenFunction &CGF, const VarDecl *VD, Address VDAddr,
    SourceLocation Loc) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

std::string CodeGenFunction::OMPBuilderCBHelpers::getNameWithSeparators(
    ArrayRef<StringRef> Parts, StringRef FirstSeparator, StringRef Separator) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::OMPBuilderCBHelpers::EmitOMPInlinedRegionBody(
    CodeGenFunction &CGF, const Stmt *RegionBodyStmt, InsertPointTy AllocaIP,
    InsertPointTy CodeGenIP, Twine RegionName) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::OMPBuilderCBHelpers::EmitOMPOutlinedRegionBody(
    CodeGenFunction &CGF, const Stmt *RegionBodyStmt, InsertPointTy AllocaIP,
    InsertPointTy CodeGenIP, Twine RegionName) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPParallelDirective(const OMPParallelDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPMetaDirective(const OMPMetaDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPLoopBody(const OMPLoopDirective &D,
                                      JumpDest LoopExit) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

llvm::CanonicalLoopInfo *
CodeGenFunction::EmitOMPCollapsedCanonicalLoopNest(const Stmt *S, int Depth) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPCanonicalLoop(const OMPCanonicalLoop *S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPInnerLoop(
    const OMPExecutableDirective &S, bool RequiresCleanup, const Expr *LoopCond,
    const Expr *IncExpr,
    const llvm::function_ref<void(CodeGenFunction &)> BodyGen,
    const llvm::function_ref<void(CodeGenFunction &)> PostIncGen) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

bool CodeGenFunction::EmitOMPLinearClauseInit(const OMPLoopDirective &D) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPLinearClauseFinal(
    const OMPLoopDirective &D,
    const llvm::function_ref<llvm::Value *(CodeGenFunction &)> CondGen) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPPrivateLoopCounters(
    const OMPLoopDirective &S, CodeGenFunction::OMPPrivateScope &LoopScope) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPLinearClause(
    const OMPLoopDirective &D, CodeGenFunction::OMPPrivateScope &PrivateScope) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPSimdInit(const OMPLoopDirective &D) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPSimdFinal(
    const OMPLoopDirective &D,
    const llvm::function_ref<llvm::Value *(CodeGenFunction &)> CondGen) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPSimdDirective(const OMPSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTileDirective(const OMPTileDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPUnrollDirective(const OMPUnrollDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPOuterLoop(
    bool DynamicOrOrdered, bool IsMonotonic, const OMPLoopDirective &S,
    CodeGenFunction::OMPPrivateScope &LoopScope,
    const CodeGenFunction::OMPLoopArguments &LoopArgs,
    const CodeGenFunction::CodeGenLoopTy &CodeGenLoop,
    const CodeGenFunction::CodeGenOrderedTy &CodeGenOrdered) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPForOuterLoop(
    const OpenMPScheduleTy &ScheduleKind, bool IsMonotonic,
    const OMPLoopDirective &S, OMPPrivateScope &LoopScope, bool Ordered,
    const OMPLoopArguments &LoopArgs,
    const CodeGenDispatchBoundsTy &CGDispatchBounds) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPDistributeOuterLoop(
    OpenMPDistScheduleClauseKind ScheduleKind, const OMPLoopDirective &S,
    OMPPrivateScope &LoopScope, const OMPLoopArguments &LoopArgs,
    const CodeGenLoopTy &CodeGenLoopContent) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPDistributeParallelForDirective(
    const OMPDistributeParallelForDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPDistributeParallelForSimdDirective(
    const OMPDistributeParallelForSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPDistributeSimdDirective(
    const OMPDistributeSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetSimdDeviceFunction(
    CodeGenModule &CGM, StringRef ParentName, const OMPTargetSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetSimdDirective(
    const OMPTargetSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

bool CodeGenFunction::EmitOMPWorksharingLoop(
    const OMPLoopDirective &S, Expr *EUB,
    const CodeGenLoopBoundsTy &CodeGenLoopBounds,
    const CodeGenDispatchBoundsTy &CGDispatchBounds) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPForDirective(const OMPForDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPForSimdDirective(const OMPForSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitSections(const OMPExecutableDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPSectionsDirective(const OMPSectionsDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPSectionDirective(const OMPSectionDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPSingleDirective(const OMPSingleDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPMasterDirective(const OMPMasterDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPMaskedDirective(const OMPMaskedDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPCriticalDirective(const OMPCriticalDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPParallelForDirective(
    const OMPParallelForDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPParallelForSimdDirective(
    const OMPParallelForSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPParallelMasterDirective(
    const OMPParallelMasterDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPParallelMaskedDirective(
    const OMPParallelMaskedDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPParallelSectionsDirective(
    const OMPParallelSectionsDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTaskBasedDirective(
    const OMPExecutableDirective &S, const OpenMPDirectiveKind CapturedRegion,
    const RegionCodeGenTy &BodyGen, const TaskGenTy &TaskGen,
    OMPTaskDataTy &Data) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetTaskBasedDirective(
    const OMPExecutableDirective &S, const RegionCodeGenTy &BodyGen,
    OMPTargetDataInfo &InputInfo) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::processInReduction(const OMPExecutableDirective &S,
                                         OMPTaskDataTy &Data,
                                         CodeGenFunction &CGF,
                                         const CapturedStmt *CS,
                                         OMPPrivateScope &Scope) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTaskDirective(const OMPTaskDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTaskyieldDirective(
    const OMPTaskyieldDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPErrorDirective(const OMPErrorDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPBarrierDirective(const OMPBarrierDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTaskwaitDirective(const OMPTaskwaitDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTaskgroupDirective(
    const OMPTaskgroupDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPFlushDirective(const OMPFlushDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPDepobjDirective(const OMPDepobjDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPScanDirective(const OMPScanDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPDistributeLoop(const OMPLoopDirective &S,
                                            const CodeGenLoopTy &CodeGenLoop,
                                            Expr *IncExpr) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPDistributeDirective(
    const OMPDistributeDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPOrderedDirective(const OMPOrderedDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::emitOMPSimpleStore(LValue LVal, RValue RVal,
                                         QualType RValTy, SourceLocation Loc) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

std::pair<bool, RValue> CodeGenFunction::EmitOMPAtomicSimpleUpdateExpr(
    LValue X, RValue E, BinaryOperatorKind BO, bool IsXLHSInRHSPart,
    llvm::AtomicOrdering AO, SourceLocation Loc,
    const llvm::function_ref<RValue(RValue)> CommonGen) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPAtomicDirective(const OMPAtomicDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetDeviceFunction(CodeGenModule &CGM,
                                                  StringRef ParentName,
                                                  const OMPTargetDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetDirective(const OMPTargetDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTeamsDirective(const OMPTeamsDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetTeamsDeviceFunction(
    CodeGenModule &CGM, StringRef ParentName,
    const OMPTargetTeamsDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetTeamsDirective(
    const OMPTargetTeamsDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetTeamsDistributeDeviceFunction(
    CodeGenModule &CGM, StringRef ParentName,
    const OMPTargetTeamsDistributeDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetTeamsDistributeDirective(
    const OMPTargetTeamsDistributeDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetTeamsDistributeSimdDeviceFunction(
    CodeGenModule &CGM, StringRef ParentName,
    const OMPTargetTeamsDistributeSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetTeamsDistributeSimdDirective(
    const OMPTargetTeamsDistributeSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTeamsDistributeDirective(
    const OMPTeamsDistributeDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTeamsDistributeSimdDirective(
    const OMPTeamsDistributeSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTeamsDistributeParallelForDirective(
    const OMPTeamsDistributeParallelForDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTeamsDistributeParallelForSimdDirective(
    const OMPTeamsDistributeParallelForSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPInteropDirective(const OMPInteropDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetTeamsDistributeParallelForDeviceFunction(
    CodeGenModule &CGM, StringRef ParentName,
    const OMPTargetTeamsDistributeParallelForDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetTeamsDistributeParallelForDirective(
    const OMPTargetTeamsDistributeParallelForDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetTeamsDistributeParallelForSimdDeviceFunction(
    CodeGenModule &CGM, StringRef ParentName,
    const OMPTargetTeamsDistributeParallelForSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetTeamsDistributeParallelForSimdDirective(
    const OMPTargetTeamsDistributeParallelForSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPCancellationPointDirective(
    const OMPCancellationPointDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPCancelDirective(const OMPCancelDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

CodeGenFunction::JumpDest
CodeGenFunction::getOMPCancelDestination(OpenMPDirectiveKind Kind) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPUseDevicePtrClause(
    const OMPUseDevicePtrClause &C, OMPPrivateScope &PrivateScope,
    const llvm::DenseMap<const ValueDecl *, llvm::Value *>
        CaptureDeviceAddrMap) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPUseDeviceAddrClause(
    const OMPUseDeviceAddrClause &C, OMPPrivateScope &PrivateScope,
    const llvm::DenseMap<const ValueDecl *, llvm::Value *>
        CaptureDeviceAddrMap) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetDataDirective(
    const OMPTargetDataDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetEnterDataDirective(
    const OMPTargetEnterDataDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetExitDataDirective(
    const OMPTargetExitDataDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetParallelDeviceFunction(
    CodeGenModule &CGM, StringRef ParentName,
    const OMPTargetParallelDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetParallelDirective(
    const OMPTargetParallelDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetParallelForDeviceFunction(
    CodeGenModule &CGM, StringRef ParentName,
    const OMPTargetParallelForDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetParallelForDirective(
    const OMPTargetParallelForDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetParallelForSimdDeviceFunction(
    CodeGenModule &CGM, StringRef ParentName,
    const OMPTargetParallelForSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetParallelForSimdDirective(
    const OMPTargetParallelForSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTaskLoopBasedDirective(const OMPLoopDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTaskLoopDirective(const OMPTaskLoopDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTaskLoopSimdDirective(
    const OMPTaskLoopSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPMasterTaskLoopDirective(
    const OMPMasterTaskLoopDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPMasterTaskLoopSimdDirective(
    const OMPMasterTaskLoopSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPParallelMasterTaskLoopDirective(
    const OMPParallelMasterTaskLoopDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPParallelMasterTaskLoopSimdDirective(
    const OMPParallelMasterTaskLoopSimdDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetUpdateDirective(
    const OMPTargetUpdateDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPGenericLoopDirective(
    const OMPGenericLoopDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPParallelGenericLoopDirective(
    const OMPLoopDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTeamsGenericLoopDirective(
    const OMPTeamsGenericLoopDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetTeamsGenericLoopDirective(
    const OMPTargetTeamsGenericLoopDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetTeamsGenericLoopDeviceFunction(
    CodeGenModule &CGM, StringRef ParentName,
    const OMPTargetTeamsGenericLoopDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetParallelGenericLoopDeviceFunction(
    CodeGenModule &CGM, StringRef ParentName,
    const OMPTargetParallelGenericLoopDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitOMPTargetParallelGenericLoopDirective(
    const OMPTargetParallelGenericLoopDirective &S) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}

void CodeGenFunction::EmitSimpleOMPExecutableDirective(
    const OMPExecutableDirective &D) {
  llvm_unreachable("OpenMP removed (APARA wash)");
}
