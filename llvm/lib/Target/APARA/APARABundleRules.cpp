//===-- APARABundleRules.cpp - bundle legality (bundler.py rules) ----------===//
#include "APARABundleRules.h"
using namespace llvm;

bool APARABundleRules::isDiv(const MachineInstr &MI) {
  return MI.getOpcode() == APARA::SDIVrr || MI.getOpcode() == APARA::UDIVrr;
}

static bool baseImm(const MachineInstr &MI, Register &Base, int64_t &Off, uint64_t &Size) {
  if (MI.getNumOperands() < 3 || !MI.getOperand(1).isReg() || !MI.getOperand(2).isImm() || !MI.hasOneMemOperand())
    return false;
  Base = MI.getOperand(1).getReg();
  Off = MI.getOperand(2).getImm();
  Size = (*MI.memoperands_begin())->getSize();
  return Size != 0 && Size != ~UINT64_C(0);
}

bool APARABundleRules::disjointSameBase(const MachineInstr &A, const MachineInstr &B) {
  Register BA, BB;
  int64_t OA, OB;
  uint64_t SA, SB;
  if (!baseImm(A, BA, OA, SA) || !baseImm(B, BB, OB, SB) || BA != BB)
    return false;
  return OA + int64_t(SA) <= OB || OB + int64_t(SB) <= OA;
}

bool APARABundleRules::mayAlias(const MachineInstr &A, const MachineInstr &B) const {
  return !disjointSameBase(A, B) && A.mayAlias(AA, B, /*UseTBAA=*/true);
}

void APARABundleRules::regs(const MachineInstr &MI, SmallVectorImpl<Register> &R, SmallVectorImpl<Register> &W) const {
  // explicit and implicit register operands; a call's register mask is not a write (the bundler sees the text only,
  // and nothing follows a call in its bundle)
  // A control transfer's IMPLICIT operands are what the target code reads / writes in later bundles (arguments,
  // return value): bundler.py's `_parse_deps` gives `$call` the explicit registers plus a write of $r1 (return
  // value), `$return` none, a branch its explicit test register -- the same here.
  // Their other register operands (RET's return value, a call's arguments) are not in the printed instruction.
  if (isCtrl(MI)) {
    if (MI.isCall())
      W.push_back(APARA::R1);
    unsigned Opc = MI.getOpcode();
    if ((Opc == APARA::BCC || Opc == APARA::CALLr) && MI.getOperand(0).isReg())
      R.push_back(MI.getOperand(0).getReg());      // `? ($i64) rs cc $goto L`, `$call rs`
    if (Opc == APARA::BCCDEC) {                    // `? rs cc --1 $goto L`: reads rs and writes it (Q6)
      R.push_back(MI.getOperand(1).getReg());
      W.push_back(MI.getOperand(0).getReg());
    }
    return;
  }
  for (const MachineOperand &O : MI.operands()) {
    if (!O.isReg() || !O.getReg().isPhysical())
      continue;
    if (O.isDef())
      W.push_back(O.getReg());
    if (O.readsReg())
      R.push_back(O.getReg());
  }
}

bool APARABundleRules::overlap(ArrayRef<Register> A, ArrayRef<Register> B) const {
  for (Register X : A)
    for (Register Y : B)
      if (TRI->regsOverlap(X, Y))
        return true;
  return false;
}

bool APARABundleRules::legal(const MachineInstr &I, const MachineInstr &J) const {
  if (isCtrl(J))
    return false;                                                       // Control
  SmallVector<Register, 8> RI, WI, RJ, WJ;
  regs(I, RI, WI);
  regs(J, RJ, WJ);
  if (overlap(RI, WJ))
    return false;                                                       // RAW
  if (overlap(WI, WJ))
    return false;                                                       // WAW
  // a $cmov writes its test register back (sign-extended + incr, unchanged for ($i64)): a LATER writer of an earlier
  // $cmov's test register may not share its bundle (bundler.py `writes & c_cmov_chk`); two $cmov reading the same
  // test register may (same value written back)
  if (J.getOpcode() == APARA::CMOV && J.getOperand(2).isReg())
    for (Register W : WI)
      if (TRI->regsOverlap(W, J.getOperand(2).getReg()))
        return false;
  if (isMem(I) && isMem(J) && J.mayStore() && mayAlias(I, J))
    return false;                                                       // MemAlias
  if (!isMem(I) && isMem(J) && overlap(WI, RJ))
    return false;                                                       // MemPhase
  if (I.isCall())
    for (Register W : WJ)
      if (TRI->regsOverlap(W, APARA::R27))
        return false;                                                   // Call after an SP write
  return true;
}

bool APARABundleRules::lanes(ArrayRef<const MachineInstr *> Open, const MachineInstr &MI) const {
  if (Open.size() >= IssueWidth)
    return false;
  unsigned Mem = 0, Div = 0;
  for (const MachineInstr *J : Open) {
    Mem += isMem(*J);
    Div += isDiv(*J);
  }
  return !(isMem(MI) && Mem >= MemLanes) && !(isDiv(MI) && Div >= DivLanes);
}

bool APARABundleRules::fits(ArrayRef<const MachineInstr *> Open, const MachineInstr &MI) const {
  if (!lanes(Open, MI))
    return false;
  for (const MachineInstr *J : Open)
    if (!legal(MI, *J))
      return false;
  return true;
}
