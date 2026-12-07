//===-- APARABundleRules.h - bundle legality shared by scheduler + packer --===//
// B1 (2026-11-18): compiler/bundler.py's `_pack_bundles` rules on MachineInstrs, used by the post-RA scheduling
// strategy (which instruction may join the open bundle) and by APARAPacketizer (which forms the bundles), so the two
// never disagree. See APARAPacketizer.cpp for the rule list and its sources.
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIB_TARGET_APARA_APARABUNDLERULES_H
#define LLVM_LIB_TARGET_APARA_APARABUNDLERULES_H
#include "APARAFacts.h"
#include "APARAInstrInfo.h"
#include "MCTargetDesc/APARAMCTargetDesc.h"
#include "llvm/Analysis/AliasAnalysis.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/CodeGen/TargetRegisterInfo.h"

namespace llvm {
struct APARABundleRules {
  static constexpr unsigned IssueWidth = APARAFacts::IssueWidth, MemLanes = APARAFacts::MemLanes, DivLanes = APARAFacts::DivLanes;
  const TargetRegisterInfo *TRI;
  AAResults *AA;
  APARABundleRules(const TargetRegisterInfo *TRI, AAResults *AA) : TRI(TRI), AA(AA) {}

  static bool isMem(const MachineInstr &MI) { return (MI.mayLoad() || MI.mayStore()) && !MI.isCall(); }
  static bool isCtrl(const MachineInstr &MI) { return MI.isCall() || MI.isBranch() || MI.isReturn() || MI.isTerminator(); }
  static bool isDiv(const MachineInstr &MI);

  // bundler.py `_mem_may_alias`: one base register, constant offsets, byte ranges apart -> disjoint (inside a bundle
  // both read the same base value: an earlier write of it would be a RAW / MemPhase split)
  static bool disjointSameBase(const MachineInstr &A, const MachineInstr &B);
  bool mayAlias(const MachineInstr &A, const MachineInstr &B) const;
  void regs(const MachineInstr &MI, SmallVectorImpl<Register> &R, SmallVectorImpl<Register> &W) const;
  bool overlap(ArrayRef<Register> A, ArrayRef<Register> B) const;
  // may `Later` share a bundle with `Earlier` (earlier in program order, already in the bundle)?
  bool legal(const MachineInstr &Later, const MachineInstr &Earlier) const;
  // may MI join the open bundle `Open` (program order), lanes and size included?
  bool fits(ArrayRef<const MachineInstr *> Open, const MachineInstr &MI) const;
  bool lanes(ArrayRef<const MachineInstr *> Open, const MachineInstr &MI) const;
};
} // namespace llvm
#endif
