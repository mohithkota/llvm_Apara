//===-- APARARebase.cpp - address-window rebasing in register-bound loops (L1) ------===//
// LOOP_ARRAY_MECHANISM.md L1 (2026-11-22). APARA loads / stores take [rs1 + imm10] (-512..511) or [rs1 + rs2]. When a
// loop addresses B + K for several constants K beyond the immediate range, instruction selection keeps one register
// per K (`$set rK 0 K` hoisted out of the loop) and uses [B + rK]: in a register-bound loop those constants push the
// loop variables onto the stack (32x32 study: 11 offset registers, spills, -6.7 % / -9.8 % when fixed by hand).
// Policy (detect / prove / cost / apply / validate / absent = unchanged):
//   detect  : in an innermost loop, LDR_* / STR_* whose index (or base) is a constant defined OUTSIDE the loop by
//             `$set r 0 K` or `+ r $r0 K`, used only as such an address operand;
//   legal   : [B + K] == [Bj + (K - 511 j)] with Bj = B + 511 j (j ADDri of 511 each, a chain); same bytes;
//   cost    : registers saved = constant registers freed - bases added; instructions added per iteration = bases if
//             B is defined inside the loop (else the bases are hoisted to the preheader: 0 per iteration);
//   apply   : only when the loop's register pressure estimate exceeds the 28-register pool AND >= 2 registers are
//             saved (with spare registers rebasing only adds instructions: what-if V1 = 0 %).
// Opt-in -apara-rebase (until proven on unseen programs); -apara-rebase-trace prints each decision.
#include "APARAFacts.h"
#include "APARA.h"
#include "APARAInstrInfo.h"
#include "llvm/CodeGen/MachineFunctionPass.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/MachineLoopInfo.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/TargetInstrInfo.h"
#include "llvm/CodeGen/TargetSubtargetInfo.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/raw_ostream.h"

using namespace llvm;

cl::opt<bool> llvm::APARARebaseOpt("apara-rebase", cl::init(false),
    cl::desc("APARA L1: rebase constant address offsets beyond imm10 in register-bound loops"));
static cl::opt<bool> RebaseTrace("apara-rebase-trace", cl::init(false), cl::desc("print each L1 decision"));
static cl::opt<unsigned> RebasePool("apara-rebase-pool", cl::init(APARAFacts::PoolRegs), cl::desc("L1: register pool size (machine model)"));

namespace {
static bool isReal(const MachineInstr &MI) {
  return !MI.isPHI() && !MI.isCopy() && !MI.isImplicitDef() && !MI.isDebugInstr() && !MI.isKill();
}

static unsigned immForm(unsigned Opc) {
  switch (Opc) {
  case APARA::LDR_I8: return APARA::LD_I8;   case APARA::LDR_U8: return APARA::LD_U8;
  case APARA::LDR_I16: return APARA::LD_I16; case APARA::LDR_U16: return APARA::LD_U16;
  case APARA::LDR_I32: return APARA::LD_I32; case APARA::LDR_U32: return APARA::LD_U32;
  case APARA::LDR_I64: return APARA::LD_I64;
  case APARA::STR_8: return APARA::ST_8;     case APARA::STR_16: return APARA::ST_16;
  case APARA::STR_32: return APARA::ST_32;   case APARA::STR_64: return APARA::ST_64;
  default: return 0;
  }
}

struct APARARebase : public MachineFunctionPass {
  static char ID;
  APARARebase() : MachineFunctionPass(ID) {}
  StringRef getPassName() const override { return "APARA address-window rebasing (L1)"; }
  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.addRequired<MachineLoopInfo>();
    AU.addPreserved<MachineLoopInfo>();
    MachineFunctionPass::getAnalysisUsage(AU);
  }

  // the loop cost model's pressure estimate (APARALoopCost.cpp): carried PHIs + loop-invariant vregs used in the
  // loop + peak of block-local live values
  static unsigned pressure(MachineLoop *L, MachineRegisterInfo &MRI) {
    DenseSet<Register> DefIn, Inv;
    for (MachineBasicBlock *B : L->blocks())
      for (MachineInstr &MI : *B)
        for (const MachineOperand &MO : MI.operands())
          if (MO.isReg() && MO.isDef() && MO.getReg().isVirtual())
            DefIn.insert(MO.getReg());
    for (MachineBasicBlock *B : L->blocks())
      for (MachineInstr &MI : *B)
        for (const MachineOperand &MO : MI.operands())
          if (MO.isReg() && MO.isUse() && MO.getReg().isVirtual() && !DefIn.count(MO.getReg()))
            Inv.insert(MO.getReg());
    unsigned Carried = 0, Peak = 0;
    for (MachineInstr &Phi : L->getHeader()->phis()) {
      (void)Phi;
      ++Carried;
    }
    for (MachineBasicBlock *B : L->blocks()) {
      DenseMap<Register, unsigned> Last;
      unsigned I = 0;
      for (MachineInstr &MI : *B) {
        for (const MachineOperand &MO : MI.operands())
          if (MO.isReg() && MO.isUse() && MO.getReg().isVirtual())
            Last[MO.getReg()] = I;
        ++I;
      }
      DenseSet<Register> Live;
      I = 0;
      for (MachineInstr &MI : *B) {
        for (const MachineOperand &MO : MI.operands())
          if (MO.isReg() && MO.isUse() && MO.getReg().isVirtual()) {
            auto It = Last.find(MO.getReg());
            if (It != Last.end() && It->second == I)
              Live.erase(MO.getReg());
          }
        for (const MachineOperand &MO : MI.operands())
          if (MO.isReg() && MO.isDef() && MO.getReg().isVirtual() && Last.count(MO.getReg()))
            Live.insert(MO.getReg());
        Peak = std::max<unsigned>(Peak, Live.size());
        ++I;
      }
    }
    return Carried + Inv.size() + Peak;
  }

  // K if R is a constant defined outside L by `$set R 0 K` or `+ R $r0 K`
  static bool constOutside(Register R, MachineLoop *L, MachineRegisterInfo &MRI, int64_t &K) {
    if (!R.isVirtual())
      return false;
    MachineInstr *D = MRI.getUniqueVRegDef(R);
    if (!D || L->contains(D->getParent()))
      return false;
    if (D->getOpcode() == APARA::SETi && D->getOperand(1).getImm() == 0) {
      K = D->getOperand(2).getImm();
      return true;
    }
    if (D->getOpcode() == APARA::ADDri && D->getOperand(1).isReg() && D->getOperand(1).getReg() == APARA::R0 &&
        D->getOperand(2).isImm()) {
      K = D->getOperand(2).getImm();
      return true;
    }
    return false;
  }

  bool runOnMachineFunction(MachineFunction &MF) override {
    if (!APARARebaseOpt)
      return false;
    MachineLoopInfo &MLI = getAnalysis<MachineLoopInfo>();
    MachineRegisterInfo &MRI = MF.getRegInfo();
    const TargetInstrInfo *TII = MF.getSubtarget().getInstrInfo();
    bool Changed = false;
    SmallVector<MachineLoop *, 16> Work(MLI.begin(), MLI.end());
    while (!Work.empty()) {
      MachineLoop *L = Work.pop_back_val();
      if (!L->getSubLoops().empty()) {
        Work.append(L->begin(), L->end());
        continue;
      }
      // candidates: (instruction, base operand index, constant register, K)
      struct Cand { MachineInstr *MI; unsigned BaseOp, IdxOp; int64_t K; };
      DenseMap<Register, SmallVector<Cand, 16>> ByBase;
      DenseSet<Register> ConstRegs;
      for (MachineBasicBlock *B : L->blocks())
        for (MachineInstr &MI : *B) {
          if (!immForm(MI.getOpcode()))
            continue;
          unsigned A = 1;                                    // LDR: rd, base, idx ; STR: rv, base, idx
          unsigned Bop = A, Iop = A + 1;
          int64_t K;
          Register Base = MI.getOperand(Bop).getReg(), Idx = MI.getOperand(Iop).getReg();
          if (constOutside(Idx, L, MRI, K)) {
          } else if (constOutside(Base, L, MRI, K)) {
            std::swap(Bop, Iop);
            std::swap(Base, Idx);
          } else
            continue;
          if (K <= 511)
            continue;                                        // folded already, or below -512 (not handled)
          ByBase[Base].push_back({&MI, Bop, Iop, K});
          ConstRegs.insert(Idx);
        }
      if (ByBase.empty())
        continue;
      // a constant register is freed only if every use of it is one of the candidate address operands
      DenseSet<Register> Freed;
      for (Register R : ConstRegs) {
        bool All = true;
        for (MachineOperand &U : MRI.use_nodbg_operands(R)) {
          bool Hit = false;
          for (auto &KV : ByBase)
            for (Cand &C : KV.second)
              if (&C.MI->getOperand(C.IdxOp) == &U)
                Hit = true;
          All &= Hit;
        }
        if (All)
          Freed.insert(R);
      }
      unsigned Bases = 0, PerIter = 0;
      for (auto &KV : ByBase) {
        unsigned J = 0;
        for (Cand &C : KV.second) {
          int64_t j = C.K <= 511 ? 0 : (C.K - 511 + 510) / 511;   // smallest j with K - 511 j <= 511
          if (C.K - 511 * j < -512)
            j--;
          J = std::max<unsigned>(J, (unsigned)j);
        }
        Bases += J;
        MachineInstr *BD = KV.first.isVirtual() ? MRI.getUniqueVRegDef(KV.first) : nullptr;
        if (BD && L->contains(BD->getParent()))
          PerIter += J;
      }
      unsigned P = pressure(L, MRI);
      int Saved = (int)Freed.size() - (int)Bases;
      bool Do = P > RebasePool && Saved >= 2;
      if (RebaseTrace) {
        const BasicBlock *HB = L->getHeader()->getBasicBlock();
        errs() << "apara-rebase " << MF.getName() << " header=" << (HB && HB->hasName() ? HB->getName() : "?")
               << " constregs=" << ConstRegs.size() << " freed=" << Freed.size() << " bases=" << Bases
               << " per-iteration=" << PerIter << " pressure=" << P << (Do ? " -> rebase\n" : " -> keep\n");
      }
      if (!Do)
        continue;
      for (auto &KV : ByBase) {
        Register Base = KV.first;
        MachineInstr *BD = Base.isVirtual() ? MRI.getUniqueVRegDef(Base) : nullptr;
        MachineBasicBlock *At;
        MachineBasicBlock::iterator Pos;
        if (BD && L->contains(BD->getParent())) {
          At = BD->getParent();
          Pos = BD->isPHI() ? At->getFirstNonPHI() : std::next(BD->getIterator());
        } else {
          At = L->getLoopPreheader();
          if (!At)
            continue;
          Pos = At->getFirstTerminator();
        }
        unsigned J = 0;
        for (Cand &C : KV.second) {
          int64_t j = C.K <= 511 ? 0 : (C.K - 511 + 510) / 511;
          if (C.K - 511 * j < -512)
            j--;
          J = std::max<unsigned>(J, (unsigned)j);
        }
        SmallVector<Register, 8> Bj{Base};
        DebugLoc DL;
        for (unsigned j = 1; j <= J; ++j) {
          Register N = MRI.createVirtualRegister(MRI.getRegClass(Base));
          BuildMI(*At, Pos, DL, TII->get(APARA::ADDri), N).addReg(Bj.back()).addImm(511);
          Bj.push_back(N);
        }
        MRI.clearKillFlags(Base);
        for (Cand &C : KV.second) {
          int64_t j = C.K <= 511 ? 0 : (C.K - 511 + 510) / 511;
          if (C.K - 511 * j < -512)
            j--;
          MachineInstr &MI = *C.MI;
          auto NB = BuildMI(*MI.getParent(), MI, MI.getDebugLoc(), TII->get(immForm(MI.getOpcode())));
          NB.add(MI.getOperand(0));                             // rd (load) or rv (store)
          NB.addReg(Bj[j]).addImm(C.K - 511 * j);
          NB.cloneMemRefs(MI);
          MI.eraseFromParent();
        }
      }
      for (Register R : Freed)
        if (MRI.use_nodbg_empty(R))
          if (MachineInstr *D = MRI.getUniqueVRegDef(R))
            D->eraseFromParent();
      Changed = true;
    }
    return Changed;
  }
};
} // namespace
char APARARebase::ID = 0;
FunctionPass *llvm::createAPARARebase() { return new APARARebase(); }
