//===-- APARAAlignGlobals.cpp - 32-byte alignment for globals >= 32 bytes --===//
//
// $ld / $st ($u256 / $u128) need a 32 / 16-byte aligned address (APARALoadStoreMerge merges only accesses LLVM proves aligned).
// Globals are laid out by the APARA AsmPrinter from 0x400 honouring each global's alignment, so giving every
// global of 32 bytes or more alignment 32 (16..31 bytes: 16) (where LLVM allows raising it) lets InferAlignment / the vectorizers prove
// 32-byte alignment of a[4k]. Cost: padding between globals only. Stack objects stay 8-byte aligned (the stack is).
//
//===----------------------------------------------------------------------===//
#include "APARAFacts.h"
#include "APARAVaStart.h"
#include "llvm/IR/DataLayout.h"
#include "llvm/IR/Module.h"

using namespace llvm;

PreservedAnalyses APARAAlignGlobalsPass::run(Module &M, ModuleAnalysisManager &) {
  const DataLayout &DL = M.getDataLayout();
  bool Changed = false;
  for (GlobalVariable &G : M.globals()) {
    if (G.isDeclaration() || G.getName().starts_with("llvm.") || !G.canIncreaseAlignment())
      continue;
    uint64_t Size = DL.getTypeAllocSize(G.getValueType());
    Align Want = Size >= APARAFacts::U256Bytes ? Align(APARAFacts::U256Bytes)
                : Size >= APARAFacts::U128Bytes ? Align(APARAFacts::U128Bytes) : Align(1);   // $u256 / $u128 (32 / 16 bytes)
    if (Want > Align(1) && G.getAlign().valueOrOne() < Want) {
      G.setAlignment(Want);
      Changed = true;
    }
  }
  return Changed ? PreservedAnalyses::none() : PreservedAnalyses::all();
}
