//===-- APARALoadStoreMerge.cpp - 4 / 2 word accesses -> one $u256 / $u128 ===//
//
// $ld / $st ($u256) move 4 consecutive words to / from a register quad in ONE memory lane (APARA has 4 lanes per
// bundle). Before register allocation (SSA; the technique of ARM's pre-RA load/store optimiser that forms LDRD/STRD
// and AArch64's LDP/STP), four simple 8-byte accesses [base + o], [base + o+8], [base + o+16], [base + o+24] with the
// same base register become one wide access when
//   - the access at o is 32-byte aligned per its LLVM memory operand (the ISA allows aligned accesses only; the
//     simulator checks just bit 0 for 32-byte transfers, so this proof is the only guard), and
//   - nothing in between may alias a moved access: loads move UP to the first of the four (no aliasing store, no
//     call / side effect in between), stores move DOWN to the last (no aliasing load / store, no call in between).
// Loads: LD256 into a new quad + one sub-register COPY per word (the coalescer folds them). Stores: REG_SEQUENCE of
// the four values + ST256. History: the old compiler's wide loads were NO-GO (R8.0, R17.2, R30.16-19) for stack
// alignment and a missing free aligned quad; here the quad is any 4 consecutive pool registers (measured) and only
// proven-aligned accesses are merged. -apara-u256=false turns it off.
//
//===----------------------------------------------------------------------===//
#include "APARA.h"
#include "APARAInstrInfo.h"
#include "APARASubtarget.h"
#include "llvm/Analysis/AliasAnalysis.h"
#include "llvm/CodeGen/MachineFunctionPass.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/MachineLoopInfo.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/ADT/DenseSet.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/Instructions.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/raw_ostream.h"
#include <algorithm>
#include <map>

using namespace llvm;

static cl::opt<bool> EnableU256("apara-u256", cl::init(true), cl::Hidden,
                                cl::desc("APARA: merge 4 aligned word loads / stores into $u256"));
// $u128 pairs: correct (gated) but OFF: measured 2026-11-17, in the loop blocks the profitability rule admits no
// unmerged 8-byte access is left after the quads (1,016 blocks, 855 + fixed set); pairs formed in 3 programs only,
// outside the hot loops, 0 tick change anywhere. Opt-in for a future rule that admits other blocks.
static cl::opt<bool> EnableU128("apara-u128", cl::init(false), cl::Hidden,
                                cl::desc("APARA: also merge 2 aligned word accesses into $u128 (pairs)"));
static cl::opt<bool> AllBlocksU256("apara-u256-all", cl::init(false), cl::Hidden,
                                   cl::desc("APARA: merge in every block (no memory-lane profitability test)"));
static cl::opt<bool> StraightU256("apara-u256-straight", cl::init(false), cl::Hidden,
                                   cl::desc("APARA: merge outside loops too"));
static cl::opt<bool> DebugU256("apara-u256-debug", cl::init(false), cl::Hidden,
                               cl::desc("APARA: print per-block register pressure and $u256 merges"));

namespace {
struct APARALoadStoreMerge : public MachineFunctionPass {
  static char ID;
  APARALoadStoreMerge() : MachineFunctionPass(ID) {}
  StringRef getPassName() const override { return "APARA $u256 load/store merge"; }
  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.addRequired<AAResultsWrapperPass>();
    AU.addRequired<MachineLoopInfo>();
    AU.setPreservesCFG();
    MachineFunctionPass::getAnalysisUsage(AU);
  }
  bool runOnMachineFunction(MachineFunction &MF) override;

private:
  AAResults *AA = nullptr;
  MachineLoopInfo *MLI = nullptr;
  const TargetInstrInfo *TII = nullptr;
  MachineRegisterInfo *MRI = nullptr;
  bool mergeBlock(MachineBasicBlock &MBB, bool Loads, unsigned N, unsigned Elem = 8);
};
} // namespace

char APARALoadStoreMerge::ID = 0;
static const unsigned QSub[4] = {APARA::sub0, APARA::sub1, APARA::sub2, APARA::sub3};

// a simple access of the given kind and element size: 8 bytes ($ld / $st ($i64), [virtual base + imm] or [a + b],
// normalised by addrOf) or 16 bytes (an explicit or merged $u128 pair, [base + imm])
static bool candidate(const MachineInstr &MI, bool Loads, unsigned Elem = 8) {
  unsigned Opc = MI.getOpcode();
  bool RI = Elem == 8 ? Opc == (Loads ? APARA::LD_I64 : APARA::ST_64) : Opc == (Loads ? APARA::LD128 : APARA::ST128);
  bool RR = Elem == 8 && Opc == (Loads ? APARA::LDR_I64 : APARA::STR_64);
  if ((!RI && !RR) || !MI.hasOneMemOperand())
    return false;
  const MachineMemOperand *M = *MI.memoperands_begin();
  if (M->isVolatile() || M->isAtomic() || M->getSize() != Elem)
    return false;
  if (!MI.getOperand(1).isReg() || !MI.getOperand(1).getReg().isVirtual())
    return false;
  if (RI ? !MI.getOperand(2).isImm() : !(MI.getOperand(2).isReg() && MI.getOperand(2).getReg().isVirtual()))
    return false;
  return !Loads || MI.getOperand(0).getReg().isVirtual();
}

// base register and offset of a candidate. [a + b] is [V + 0] when a register V = a + b (ADDrr, either order)
// exists; V must be available at the merge point (checked by the caller). No such V: no base (not merged).
static bool addrOf(const MachineInstr &MI, const MachineRegisterInfo &MRI, Register &Base, int64_t &Off) {
  if (MI.getOperand(2).isImm()) {
    Base = MI.getOperand(1).getReg();
    Off = MI.getOperand(2).getImm();
    return true;
  }
  Register A = MI.getOperand(1).getReg(), B = MI.getOperand(2).getReg();
  for (const MachineInstr &U : MRI.use_nodbg_instructions(A))
    if (U.getOpcode() == APARA::ADDrr && U.getOperand(0).getReg().isVirtual() &&
        ((U.getOperand(1).getReg() == A && U.getOperand(2).getReg() == B) ||
         (U.getOperand(1).getReg() == B && U.getOperand(2).getReg() == A))) {
      Base = U.getOperand(0).getReg();
      Off = 0;
      return true;
    }
  return false;
}

// N accesses of Elem bytes -> one access of N * Elem bytes: words x4 / pairs x2 -> $u256 (quad), words x2 -> $u128
// (pair). The first address must be aligned to N * Elem bytes.
bool APARALoadStoreMerge::mergeBlock(MachineBasicBlock &MBB, bool Loads, unsigned N, unsigned Elem) {
  unsigned Bytes = N * Elem;
  std::vector<MachineInstr *> Seq;
  std::map<const MachineInstr *, unsigned> Pos;
  for (MachineInstr &MI : MBB) {
    Pos[&MI] = Seq.size();
    Seq.push_back(&MI);
  }
  std::vector<bool> Used(Seq.size(), false);
  bool Changed = false;
  for (unsigned I = 0; I < Seq.size(); ++I) {
    MachineInstr *Head = Seq[I];
    Register Base;
    int64_t O;
    if (Used[I] || !candidate(*Head, Loads, Elem) || (*Head->memoperands_begin())->getAlign() < Align(Bytes) ||
        !addrOf(*Head, *MRI, Base, O) || !isInt<10>(O))
      continue;
    MachineInstr *G[4] = {Head, nullptr, nullptr, nullptr};
    for (unsigned J = 0; J < Seq.size(); ++J) {          // partners anywhere in the block, nearest first
      Register B2;
      int64_t O2;
      if (J == I || Used[J] || !candidate(*Seq[J], Loads, Elem) || !addrOf(*Seq[J], *MRI, B2, O2) || B2 != Base)
        continue;
      int64_t D = O2 - O;
      if (D > 0 && D % Elem == 0 && D / Elem < (int64_t)N) {
        unsigned K = D / Elem;
        if (!G[K] || (Pos[Seq[J]] > I ? Pos[Seq[J]] - I : I - Pos[Seq[J]]) <
                         (Pos[G[K]] > I ? Pos[G[K]] - I : I - Pos[G[K]]))
          G[K] = Seq[J];
      }
    }
    bool Full = true;
    for (unsigned K = 1; K < N; ++K) Full &= G[K] != nullptr;
    if (!Full)
      continue;
    ArrayRef<MachineInstr *> GS(G, N);
    unsigned Lo = Seq.size(), Hi = 0;
    for (MachineInstr *X : GS) { Lo = std::min(Lo, Pos[X]); Hi = std::max(Hi, Pos[X]); }
    unsigned At = Loads ? Lo : Hi;                        // loads move up, stores move down
    bool Ok = true;
    if (MachineInstr *Def = MRI->getUniqueVRegDef(Base))  // the base must exist at the merge point
      if (Def->getParent() == &MBB && Pos[Def] >= At + (Loads ? 0 : 1))
        Ok = false;
    for (MachineInstr *X : GS) {
      unsigned P = Pos[X];
      unsigned A = std::min(P, At) + 1, B = std::max(P, At);
      for (unsigned Q = A; Q < B && Ok; ++Q) {
        MachineInstr &Y = *Seq[Q];
        if (Y.isCall() || Y.hasUnmodeledSideEffects() || Y.hasOrderedMemoryRef())
          Ok = false;
        else if ((Loads ? Y.mayStore() : (Y.mayLoad() || Y.mayStore())) &&
                 std::find(GS.begin(), GS.end(), &Y) == GS.end() && Y.mayAlias(AA, *X, true))
          Ok = false;
      }
      if (!Ok)
        break;
    }
    if (!Ok)
      continue;

    MachineFunction &MF = *MBB.getParent();
    MachineInstr *InsMI = Seq[At];
    MachineBasicBlock::iterator Ins = Loads ? MachineBasicBlock::iterator(InsMI)
                                            : std::next(MachineBasicBlock::iterator(InsMI));
    DebugLoc DL = Head->getDebugLoc();
    MachineMemOperand *MMO = MF.getMachineMemOperand(*Head->memoperands_begin(), 0, Bytes);
    bool Quad = Bytes == 32;
    Register QR = MRI->createVirtualRegister(Quad ? &APARA::QPRRegClass : &APARA::DPRRegClass);
    MRI->clearKillFlags(Base);
    if (Loads) {
      BuildMI(MBB, Ins, DL, TII->get(Quad ? APARA::LD256 : APARA::LD128), QR).addReg(Base).addImm(O)
          .addMemOperand(MMO);
      for (unsigned K = 0; K < N; ++K)
        if (Elem == 8)
          BuildMI(MBB, Ins, DL, TII->get(TargetOpcode::COPY), G[K]->getOperand(0).getReg()).addReg(QR, 0, QSub[K]);
        else                                              // a pair = words 2K, 2K+1 of the quad
          BuildMI(MBB, Ins, DL, TII->get(TargetOpcode::REG_SEQUENCE), G[K]->getOperand(0).getReg())
              .addReg(QR, 0, QSub[2 * K]).addImm(APARA::sub0).addReg(QR, 0, QSub[2 * K + 1]).addImm(APARA::sub1);
    } else {
      Register V[4];
      for (unsigned K = 0; K < N; ++K) {
        V[K] = G[K]->getOperand(0).getReg();
        if (!V[K].isVirtual() && Elem == 8) {             // e.g. $r0 (a stored zero): REG_SEQUENCE needs vregs
          Register T = MRI->createVirtualRegister(&APARA::GPRRegClass);
          BuildMI(MBB, Ins, DL, TII->get(TargetOpcode::COPY), T).addReg(V[K]);
          V[K] = T;
        } else {
          MRI->clearKillFlags(V[K]);
        }
      }
      MachineInstrBuilder RS = BuildMI(MBB, Ins, DL, TII->get(TargetOpcode::REG_SEQUENCE), QR);
      for (unsigned K = 0; K < N; ++K)
        if (Elem == 8)
          RS.addReg(V[K]).addImm(QSub[K]);
        else                                              // pair K -> words 2K, 2K+1 of the quad
          RS.addReg(V[K], 0, APARA::sub0).addImm(QSub[2 * K]).addReg(V[K], 0, APARA::sub1).addImm(QSub[2 * K + 1]);
      BuildMI(MBB, Ins, DL, TII->get(Quad ? APARA::ST256 : APARA::ST128)).addReg(QR, RegState::Kill).addReg(Base)
          .addImm(O).addMemOperand(MMO);
    }
    for (MachineInstr *X : GS) {
      Used[Pos[X]] = true;
      X->eraseFromParent();
    }
    Changed = true;
    return true | mergeBlock(MBB, Loads, N, Elem);                 // positions changed: rescan the block
  }
  return Changed;
}

// Peak number of live register WORDS in the block (backward scan; a quad counts 4). Live-out = a register used in
// another block or by a PHI (loop back-edge); values defined outside count from the block start to their last use.
static unsigned peakWords(MachineBasicBlock &MBB, const MachineRegisterInfo &MRI) {
  auto W = [&](Register R) {
    return MRI.getRegClass(R) == &APARA::QPRRegClass ? 4u : MRI.getRegClass(R) == &APARA::DPRRegClass ? 2u : 1u;
  };
  DenseSet<Register> Live;
  unsigned Cur = 0, Peak = 0;
  for (MachineInstr &MI : MBB)
    for (MachineOperand &MO : MI.operands())
      if (MO.isReg() && MO.isDef() && MO.getReg().isVirtual())
        for (MachineInstr &U : MRI.use_nodbg_instructions(MO.getReg()))
          if (U.getParent() != &MBB || U.isPHI()) {
            if (Live.insert(MO.getReg()).second) Cur += W(MO.getReg());
            break;
          }
  Peak = Cur;
  for (MachineInstr &MI : llvm::reverse(MBB)) {
    if (MI.isPHI())
      continue;
    for (MachineOperand &MO : MI.operands())
      if (MO.isReg() && MO.isDef() && MO.getReg().isVirtual() && Live.erase(MO.getReg()))
        Cur -= W(MO.getReg());
    for (MachineOperand &MO : MI.operands())
      if (MO.isReg() && MO.isUse() && MO.getReg().isVirtual() && Live.insert(MO.getReg()).second)
        Cur += W(MO.getReg());
    Peak = std::max(Peak, Cur);
  }
  return Peak;
}

bool APARALoadStoreMerge::runOnMachineFunction(MachineFunction &MF) {
  if (!EnableU256 || skipFunction(MF.getFunction()))
    return false;
  AA = &getAnalysis<AAResultsWrapperPass>().getAAResults();
  MLI = &getAnalysis<MachineLoopInfo>();
  TII = MF.getSubtarget().getInstrInfo();
  MRI = &MF.getRegInfo();
  bool Changed = false;
  for (MachineBasicBlock &MBB : MF) {
    unsigned Before = DebugU256 ? peakWords(MBB, *MRI) : 0;
    unsigned NMem = 0, NAll = 0;
    for (MachineInstr &MI : MBB)
      if (!MI.isPHI() && !MI.isCopy() && !MI.isDebugInstr() && !MI.isImplicitDef() && !MI.isTerminator()) {
        ++NAll;
        NMem += MI.mayLoad() || MI.mayStore();
      }
    // Profitability (machine model: 4 memory lanes, 8 issue slots per bundle): a wide access saves memory LANES
    // only. Merge where the block is lane-bound, ceil(mem / 4) >= ceil(all / 8); in an issue- / ALU-bound block it
    // only adds register pressure (quads, earlier loads) -- the old R17.2 lesson, measured again here.
    bool LaneBound = (NMem + 3) / 4 >= (NAll + 7) / 8;
    // Only inside loops: the lanes saved repeat every iteration there; in straight-line code (measured on the 855
    // set: 134 faster / 93 slower, worst x2.16) a quad's 4-consecutive-register constraint and the bundler's lack
    // of renaming serialise successive wide stores through reused quads for at most a few bundles saved.
    bool InLoop = MLI->getLoopFor(&MBB) != nullptr;
    bool C = false;
    if ((LaneBound || AllBlocksU256) && (InLoop || StraightU256)) {
      C = mergeBlock(MBB, true, 4);                      // 4 words -> quad
      C |= mergeBlock(MBB, false, 4);
      if (EnableU128) {                                  // 2 words -> pair (opt-in)
        C |= mergeBlock(MBB, true, 2);
        C |= mergeBlock(MBB, false, 2);
      }
    }
    // 2 pairs -> quad (explicit $u128 or merged pairs): the words already sit in consecutive registers, so the quad
    // adds almost no register constraint; the lane test (made for word merging) does not apply -- loops only.
    // Measured on an explicit-__ld128 row loop: 159 ticks as pairs, 151 as quads (plain C words -> quads: 155).
    if (InLoop || StraightU256) {
      C |= mergeBlock(MBB, true, 2, 16);
      C |= mergeBlock(MBB, false, 2, 16);
    }
    if (DebugU256) {                                   // census: every block, after merging
      unsigned A8 = 0, A16 = 0, A32 = 0;
      for (MachineInstr &MI : MBB)
        if (candidate(MI, true) || candidate(MI, false)) {
          Align AL = (*MI.memoperands_begin())->getAlign();
          (AL >= Align(32) ? A32 : AL >= Align(16) ? A16 : A8)++;
          if (AL < Align(16)) {                         // census: what an only-8-byte-aligned access points into
            const Value *V = (*MI.memoperands_begin())->getValue();
            const Value *O = V ? getUnderlyingObject(V) : nullptr;
            const char *K = !V ? "no-IR-value(spill/frame)" : isa<AllocaInst>(O) ? "stack" : isa<GlobalVariable>(O)
                          ? "global" : isa<Argument>(O) ? "pointer-argument" : "other-pointer";
            errs() << "[u256-a8] " << (InLoop ? "loop " : "straight ") << K << " " << (O && O->hasName() ? O->getName() : StringRef("-")) << "\n";
          }
          if (AL >= Align(32)) {                        // which object a mergeable group belongs to
            const Value *V = (*MI.memoperands_begin())->getValue();
            const Value *O = V ? getUnderlyingObject(V) : nullptr;
            errs() << "[u256-obj] " << (InLoop ? "loop " : "straight ") << (MI.mayStore() ? "st " : "ld ")
                   << (O && O->hasName() ? O->getName() : StringRef(O && isa<AllocaInst>(O) ? "<stack>" : "<?>"))
                   << "\n";
          }
        }
      errs() << "[u256-census] " << MF.getName() << " bb" << MBB.getNumber() << " loop " << InLoop << " lane "
             << LaneBound << " mem " << NMem << " all " << NAll << " left_a32 " << A32 << " left_a16 " << A16
             << " left_a8 " << A8 << "\n";
    }
    if (false) {
      unsigned A8 = 0, A16 = 0, A32 = 0;                 // unmerged simple word accesses by proven alignment
      for (MachineInstr &MI : MBB)
        if (candidate(MI, true) || candidate(MI, false)) {
          Align AL = (*MI.memoperands_begin())->getAlign();
          (AL >= Align(32) ? A32 : AL >= Align(16) ? A16 : A8)++;
        }
      errs() << "[u256-left] " << MF.getName() << " bb" << MBB.getNumber() << " align8 " << A8 << " align16 " << A16
             << " align32 " << A32 << "\n";
    }
    if (DebugU256 && C) {
      unsigned NW = 0;
      for (MachineInstr &MI : MBB)
        NW += MI.getOpcode() == APARA::LD256 || MI.getOpcode() == APARA::ST256 || MI.getOpcode() == APARA::LD128 ||
              MI.getOpcode() == APARA::ST128;
      errs() << "[u256] " << MF.getName() << " bb" << MBB.getNumber() << " peak_words " << Before << " -> "
             << peakWords(MBB, *MRI) << " wide " << NW << " mem " << NMem << " all " << NAll << "\n";
    }
    Changed |= C;
  }
  return Changed;
}

FunctionPass *llvm::createAPARALoadStoreMerge() { return new APARALoadStoreMerge(); }
