//===-- APARAOptTypedTest.cpp - fold a cast into the branch's test type -----===//
// IPB Target 1a (2026-11-21; found by the Target-1a design review, ipb/llvm/fable_1a/DESIGN_1A.md 2.1).
// The branch `? (type) rs cc $goto L` tests Sign_Extend_64(Nbits-1, rs) for a signed test type (simulator
// McodeExecute.cpp ___execute_branch_operation___). CAUTION (McodeUtils.cpp): Sign_Extend_64 only ORs ones above
// bit N-1 when that bit is 1; when it is 0 the upper bits are NOT cleared -- so the fold below is legal only when the
// cast's source has clean upper bits (upperClean). The back end always tested ($i64), so a
// `$cast` whose only use is a branch cost one instruction and one bundle on the chain. This MachineSSA peephole
// (right after instruction selection) rewrites
//   r = $cast ($i64) (iN) x ; ? ($i64) r cc L        ->   ? (iN) x cc L          (any of the six conditions)
//   r = $cast ($i64) (uN) x ; ? ($i64) r ==/!= L     ->   ? (iN) x ==/!= L       (low N bits zero <=> sext zero)
// when the cast has no other use. Unsigned test types are never emitted: the simulator tests the raw register for
// them. The test type lives in bits 4-5 of the condition operand (APARA.h APARACC::width), so branch analysis,
// reversal and insertion carry it; EarlyIfConversion refuses typed tests ($cmov stays ($i64)); APARADecBranch only
// matches untyped tests. Technique: typed compares (PowerPC cmpw / cmpd, AArch64 w / x compares), the RISC-V
// sign-extension folding of RISCVOptWInstrs. Never adds an instruction.
#include "APARA.h"
#include "APARAInstrInfo.h"
#include "llvm/CodeGen/MachineFunctionPass.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/raw_ostream.h"
using namespace llvm;

cl::opt<bool> llvm::APARATypedTest("apara-typed-test", cl::init(false),
    cl::desc("APARA IPB: fold a cast that only feeds a branch into the branch's test type (? ($i32) x)"));

namespace {
// Are the bits of R above its low N bits provably zero or a sign extension of bit N-1? That is what the simulator's
// branch test needs: Sign_Extend_64 does NOT clear
// the upper bits when bit N-1 is 0 (McodeUtils.cpp), so `? (iN) x` equals the N-bit test only when x's upper bits
// are zero or already the sign extension (2026-11-21: pr56799 WRONG with a 32-bit load under a ($i16) test).
static bool upperClean(const MachineRegisterInfo &MRI, Register R, unsigned N, unsigned Depth = 0) {
  if (!R.isVirtual() || Depth > 4)
    return false;
  const MachineInstr *D = MRI.getUniqueVRegDef(R);
  if (!D)
    return false;
  auto Bits = [&](unsigned Opc) -> unsigned {     // the source width this opcode extends from (0 = none)
    switch (Opc) {
    case APARA::LD_I8: case APARA::LD_U8: case APARA::LDR_I8: case APARA::LDR_U8:
    case APARA::CAST_I8: case APARA::CAST_U8: return 8;
    case APARA::LD_I16: case APARA::LD_U16: case APARA::LDR_I16: case APARA::LDR_U16:
    case APARA::CAST_I16: case APARA::CAST_U16: return 16;
    case APARA::LD_I32: case APARA::LD_U32: case APARA::LDR_I32: case APARA::LDR_U32:
    case APARA::CAST_I32: case APARA::CAST_U32: return 32;
    default: return 0;
    }
  };
  if (unsigned B = Bits(D->getOpcode()))
    return B <= N;                                 // zero- or sign-extended from B <= N bits
  switch (D->getOpcode()) {
  case APARA::ANDri:                               // an AND with a mask that fits in N-1 bits clears the rest
    if (D->getOperand(2).isImm() && D->getOperand(2).getImm() >= 0 &&
        (uint64_t)D->getOperand(2).getImm() < (uint64_t(1) << (N - 1)))
      return true;
    return upperClean(MRI, D->getOperand(1).getReg(), N, Depth + 1);
  default:
    return false;
  }
}

struct APARAOptTypedTest : public MachineFunctionPass {
  static char ID;
  APARAOptTypedTest() : MachineFunctionPass(ID) {}
  StringRef getPassName() const override { return "APARA typed branch tests"; }
  bool runOnMachineFunction(MachineFunction &MF) override {
    MachineRegisterInfo &MRI = MF.getRegInfo();
    bool Changed = false;
    for (MachineBasicBlock &MBB : MF)
      for (MachineInstr &MI : MBB.terminators()) {
        if (MI.getOpcode() != APARA::BCC || !MI.getOperand(0).isReg())
          continue;
        Register R = MI.getOperand(0).getReg();
        unsigned CC = MI.getOperand(1).getImm();
        if (!R.isVirtual() || APARACC::width(CC) || !MRI.hasOneNonDBGUse(R))
          continue;
        MachineInstr *D = MRI.getUniqueVRegDef(R);
        if (!D)
          continue;
        unsigned W = 0;
        bool Unsigned = false;
        switch (D->getOpcode()) {
        case APARA::CAST_I32: W = 1; break;
        case APARA::CAST_I16: W = 2; break;
        case APARA::CAST_I8:  W = 3; break;
        case APARA::CAST_U32: W = 1; Unsigned = true; break;
        case APARA::CAST_U16: W = 2; Unsigned = true; break;
        case APARA::CAST_U8:  W = 3; Unsigned = true; break;
        default: continue;
        }
        unsigned C = APARACC::cond(CC);
        if (Unsigned && C != APARACC::EQ && C != APARACC::NE)
          continue;
        Register Src = D->getOperand(1).getReg();
        if (!Src.isVirtual() || !upperClean(MRI, Src, 8u << (3 - W)))
          continue;                                // upper bits of the source not provably clean: keep the cast
        MI.getOperand(0).setReg(Src);
        MI.getOperand(0).setIsKill(false);
        MI.getOperand(1).setImm(APARACC::withWidth(C, W));
        MRI.clearKillFlags(Src);
        D->eraseFromParent();
        Changed = true;
      }
    return Changed;
  }
};
} // namespace
char APARAOptTypedTest::ID = 0;
FunctionPass *llvm::createAPARAOptTypedTest() { return new APARAOptTypedTest(); }
