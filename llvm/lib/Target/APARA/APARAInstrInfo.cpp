#include "APARAFacts.h"
#include "llvm/Support/CommandLine.h"
#include <set>
//===-- APARAInstrInfo.cpp - APARA instruction information ------------------===//
#include "APARAInstrInfo.h"
#include "APARASubtarget.h"
#include "llvm/CodeGen/DFAPacketizer.h"
#include "APARABundleRules.h"
#include "llvm/CodeGen/LivePhysRegs.h"
#include "llvm/CodeGen/MachinePipeliner.h"
#include "APARA.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/MachineMemOperand.h"
#include "llvm/Support/ErrorHandling.h"

#define GET_INSTRINFO_CTOR_DTOR
#include "APARAGenInstrInfo.inc"

using namespace llvm;

APARAInstrInfo::APARAInstrInfo() : APARAGenInstrInfo(APARA::ADJCALLSTACKDOWN, APARA::ADJCALLSTACKUP) {}

// register copy = `+ rd ($i64) $r0 rs` (the existing codegen's copy)
static const unsigned QSub[4] = {APARA::sub0, APARA::sub1, APARA::sub2, APARA::sub3};

void APARAInstrInfo::copyPhysReg(MachineBasicBlock &MBB, MachineBasicBlock::iterator I, const DebugLoc &DL,
                                 MCRegister Dst, MCRegister Src, bool KillSrc) const {
  bool IsQ = APARA::QPRRegClass.contains(Dst, Src), IsD = APARA::DPRRegClass.contains(Dst, Src);
  if (IsQ || IsD) {                                      // quad / pair: word moves, ordered so overlaps are safe
    const TargetRegisterInfo &TRI = getRegisterInfo();
    int N = IsQ ? 4 : 2;
    bool Down = TRI.getEncodingValue(TRI.getSubReg(Dst, APARA::sub0)) > TRI.getEncodingValue(TRI.getSubReg(Src, APARA::sub0));
    for (int K = 0; K < N; ++K) {
      unsigned S = QSub[Down ? N - 1 - K : K];
      BuildMI(MBB, I, DL, get(APARA::ADDrr), TRI.getSubReg(Dst, S)).addReg(APARA::R0)
          .addReg(TRI.getSubReg(Src, S), getKillRegState(KillSrc));
    }
    return;
  }
  BuildMI(MBB, I, DL, get(APARA::ADDrr), Dst).addReg(APARA::R0).addReg(Src, getKillRegState(KillSrc));
}

// M2 (2026-11-18): spills / reloads carry a memory operand for their stack slot (LLVM practice). Without it every
// spill is an unknown memory access: the scheduler's dependence graph makes it a BARRIER for all loads and stores, so
// reloads could not move above unrelated spills (B1's 855 losses: op_53, vi_*_06). -apara-spill-mmo.
// 2026-12-05 bug fix (stepsets/divguard_20261205): $div with a zero divisor traps on the engine (the simulator does a
// host C divide: SIGFPE; the ISA reference defines no result). LLVM's machine passes treat SDIVrr / UDIVrr like an add,
// so early if-conversion speculated a guarded divide (b03_guard_div: `if (d != 0) q = x / d` -> divide always, $cmov
// after) and MachineLICM may hoist one out of a conditional block. The hook keeps them on their original paths only.
static cl::opt<bool> DivGuard("apara-div-guard", cl::init(true), cl::Hidden,
    cl::desc("never execute a divide on a path where the source did not (early-ifcvt, MachineLICM) (2026-12-05; default on 2026-12-05, stepsets/divguard_20261205)"));
bool APARAInstrInfo::mayTrapIfSpeculated(const MachineInstr &MI) const {
  return DivGuard && (MI.getOpcode() == APARA::SDIVrr || MI.getOpcode() == APARA::UDIVrr);
}

static cl::opt<bool> SpillMMO("apara-spill-mmo", cl::init(true),
                              cl::desc("APARA: spill / reload instructions carry their stack-slot memory operand"));
static MachineMemOperand *slotMMO(MachineBasicBlock &MBB, int FI, bool Store, uint64_t Size) {
  MachineFunction &MF = *MBB.getParent();
  return MF.getMachineMemOperand(MachinePointerInfo::getFixedStack(MF, FI),
                                 Store ? MachineMemOperand::MOStore : MachineMemOperand::MOLoad, Size,
                                 MF.getFrameInfo().getObjectAlign(FI));
}

void APARAInstrInfo::storeRegToStackSlot(MachineBasicBlock &MBB, MachineBasicBlock::iterator I, Register Src,
                                         bool IsKill, int FI, const TargetRegisterClass *RC,
                                         const TargetRegisterInfo *, Register) const {
  DebugLoc DL = I != MBB.end() ? I->getDebugLoc() : DebugLoc();
  if (RC == &APARA::QPRRegClass || RC == &APARA::DPRRegClass) {   // quad / pair spill: one pseudo, expanded after RA
    auto B = BuildMI(MBB, I, DL, get(RC == &APARA::QPRRegClass ? APARA::QSPILL : APARA::DSPILL)).addReg(Src, getKillRegState(IsKill)).addFrameIndex(FI).addImm(0);
    if (SpillMMO)
      B.addMemOperand(slotMMO(MBB, FI, true, RC == &APARA::QPRRegClass ? 32 : 16));
    return;
  }
  auto B = BuildMI(MBB, I, DL, get(APARA::ST_64)).addReg(Src, getKillRegState(IsKill)).addFrameIndex(FI).addImm(0);
  if (SpillMMO)
    B.addMemOperand(slotMMO(MBB, FI, true, 8));
}

void APARAInstrInfo::loadRegFromStackSlot(MachineBasicBlock &MBB, MachineBasicBlock::iterator I, Register Dst,
                                          int FI, const TargetRegisterClass *RC, const TargetRegisterInfo *,
                                          Register) const {
  DebugLoc DL = I != MBB.end() ? I->getDebugLoc() : DebugLoc();
  if (RC == &APARA::QPRRegClass || RC == &APARA::DPRRegClass) {   // quad / pair reload: one pseudo
    auto B = BuildMI(MBB, I, DL, get(RC == &APARA::QPRRegClass ? APARA::QRELOAD : APARA::DRELOAD), Dst).addFrameIndex(FI).addImm(0);
    if (SpillMMO)
      B.addMemOperand(slotMMO(MBB, FI, false, RC == &APARA::QPRRegClass ? 32 : 16));
    return;
  }
  auto B = BuildMI(MBB, I, DL, get(APARA::LD_I64), Dst).addFrameIndex(FI).addImm(0);
  if (SpillMMO)
    B.addMemOperand(slotMMO(MBB, FI, false, 8));
}

// Cond = { rs, cc } of a BCC.
bool APARAInstrInfo::analyzeBranch(MachineBasicBlock &MBB, MachineBasicBlock *&TBB, MachineBasicBlock *&FBB,
                                   SmallVectorImpl<MachineOperand> &Cond, bool) const {
  MachineBasicBlock::iterator I = MBB.getLastNonDebugInstr();
  if (I == MBB.end() || !isUnpredicatedTerminator(*I))
    return false;                                            // falls through
  MachineInstr *Last = &*I;
  MachineInstr *Prev = (I != MBB.begin() && isUnpredicatedTerminator(*std::prev(I))) ? &*std::prev(I) : nullptr;
  if (Prev && Prev != &*MBB.begin() && isUnpredicatedTerminator(*std::prev(std::prev(I))))
    return true;                                             // three terminators: not analysable
  if (!Prev) {
    if (Last->getOpcode() == APARA::BR) { TBB = Last->getOperand(0).getMBB(); return false; }
    if (Last->getOpcode() == APARA::BCC) {
      TBB = Last->getOperand(2).getMBB();
      Cond.push_back(Last->getOperand(0));
      Cond.push_back(Last->getOperand(1));
      return false;
    }
    return true;                                             // return etc.
  }
  if (Prev->getOpcode() == APARA::BCC && Last->getOpcode() == APARA::BR) {
    TBB = Prev->getOperand(2).getMBB();
    FBB = Last->getOperand(0).getMBB();
    Cond.push_back(Prev->getOperand(0));
    Cond.push_back(Prev->getOperand(1));
    return false;
  }
  return true;
}

unsigned APARAInstrInfo::removeBranch(MachineBasicBlock &MBB, int *BytesRemoved) const {
  unsigned N = 0;
  MachineBasicBlock::iterator I = MBB.end();
  while (I != MBB.begin()) {
    --I;
    if (I->isDebugInstr())
      continue;
    if (I->getOpcode() != APARA::BR && I->getOpcode() != APARA::BCC)
      break;
    I->eraseFromParent();
    I = MBB.end();
    ++N;
  }
  if (BytesRemoved)
    *BytesRemoved = 4 * N;
  return N;
}

unsigned APARAInstrInfo::insertBranch(MachineBasicBlock &MBB, MachineBasicBlock *TBB, MachineBasicBlock *FBB,
                                      ArrayRef<MachineOperand> Cond, const DebugLoc &DL, int *BytesAdded) const {
  unsigned N = 0;
  if (Cond.empty()) {
    BuildMI(&MBB, DL, get(APARA::BR)).addMBB(TBB);
    N = 1;
  } else {
    BuildMI(&MBB, DL, get(APARA::BCC)).add(Cond[0]).add(Cond[1]).addMBB(TBB);
    N = 1;
    if (FBB) {
      BuildMI(&MBB, DL, get(APARA::BR)).addMBB(FBB);
      N = 2;
    }
  }
  if (BytesAdded)
    *BytesAdded = 4 * N;
  return N;
}

bool APARAInstrInfo::reverseBranchCondition(SmallVectorImpl<MachineOperand> &Cond) const {
  Cond[1].setImm(APARACC::reverse(Cond[1].getImm()));
  return false;
}

// QSPILL / QRELOAD -> 4 word stores / loads at [base + imm + 8k] (eliminateFrameIndex keeps imm + 24 in imm10).
// A reload whose base register is a word of the destination quad loads that word last.
bool APARAInstrInfo::expandPostRAPseudo(MachineInstr &MI) const {
  unsigned Opc = MI.getOpcode();
  if (Opc != APARA::QSPILL && Opc != APARA::QRELOAD && Opc != APARA::DSPILL && Opc != APARA::DRELOAD)
    return false;
  int N = (Opc == APARA::QSPILL || Opc == APARA::QRELOAD) ? 4 : 2;
  bool IsSpill = Opc == APARA::QSPILL || Opc == APARA::DSPILL;
  const TargetRegisterInfo &TRI = getRegisterInfo();
  MachineBasicBlock &MBB = *MI.getParent();
  DebugLoc DL = MI.getDebugLoc();
  Register Q = MI.getOperand(0).getReg(), Base = MI.getOperand(1).getReg();
  int64_t Imm = MI.getOperand(2).getImm();
  bool Kill = IsSpill && MI.getOperand(0).isKill();
  int Order[4] = {0, 1, 2, 3}, Last = -1;
  for (int K = 0; K < N; ++K)
    if (!IsSpill && Register(TRI.getSubReg(Q, QSub[K])) == Base)
      Last = K;
  if (Last >= 0) {
    int P = 0;
    for (int K = 0; K < N; ++K) if (K != Last) Order[P++] = K;
    Order[N - 1] = Last;
  }
  // a spilled quad may have words that were never written (sub-register liveness): store those as `undef`
  LivePhysRegs Defined(TRI);
  if (IsSpill) {
    Defined.addLiveIns(MBB);
    SmallVector<std::pair<MCPhysReg, const MachineOperand *>, 8> Clobbers;
    for (MachineInstr &P : MBB) {
      if (&P == &MI)
        break;
      Clobbers.clear();                                  // stepForward appends: one list per instruction
      Defined.stepForward(P, Clobbers);
    }
  }
  MachineFunction &MF = *MBB.getParent();
  const MachineMemOperand *Whole = MI.hasOneMemOperand() ? *MI.memoperands_begin() : nullptr;
  for (int K : ArrayRef<int>(Order, N)) {
    Register W = TRI.getSubReg(Q, QSub[K]);
    MachineInstrBuilder B;
    if (IsSpill)
      B = BuildMI(MBB, MI, DL, get(APARA::ST_64))
          .addReg(W, getKillRegState(Kill) | (Defined.contains(W) ? 0 : RegState::Undef))
          .addReg(Base).addImm(Imm + 8 * K);
    else
      B = BuildMI(MBB, MI, DL, get(APARA::LD_I64), W).addReg(Base).addImm(Imm + 8 * K);
    if (Whole)                                         // word K of the slot
      B.addMemOperand(MF.getMachineMemOperand(Whole, 8 * K, 8));
  }
  MI.eraseFromParent();
  return true;
}

#include "APARAGenDFAPacketizer.inc"

DFAPacketizer *APARAInstrInfo::CreateTargetScheduleState(const TargetSubtargetInfo &STI) const {
  const InstrItineraryData *II = STI.getInstrItineraryData();
  return static_cast<const APARASubtarget &>(STI).createDFAPacketizer(II);
}

// B1 (2026-11-18): after register allocation an instruction that writes SP is not a scheduling boundary (LLVM's
// default): SP is an ordinary physical register there, every use and def of it is in the dependence graph, and
// bundler.py packs the frame setup / restore with independent work. Before register allocation the default holds
// (call-frame pseudos).
bool APARAInstrInfo::isSchedulingBoundary(const MachineInstr &MI, const MachineBasicBlock *MBB,
                                          const MachineFunction &MF) const {
  if (MF.getProperties().hasProperty(MachineFunctionProperties::Property::NoVRegs))
    return MI.isTerminator() || MI.isPosition() || MI.getOpcode() == TargetOpcode::INLINEASM_BR;
  return TargetInstrInfo::isSchedulingBoundary(MI, MBB, MF);
}

// B1 (2026-11-18): two accesses `[rb + c1]` / `[rb + c2]` through the SAME base register whose byte ranges do not
// meet are disjoint (compiler/bundler.py `_mem_may_alias`; LLVM's AArch64 / RISC-V hooks do the same). A redefinition
// of rb between them is a register dependence, which orders the pair anyway.
static cl::opt<bool> NoTrivialDisjoint("apara-no-trivial-disjoint", cl::init(false), cl::Hidden,
                                       cl::desc("APARA: measurement only -- switch the same-base disjointness hook off"));
// AFTER register allocation only: measured target-wide (all passes) it sped up the fixed 192 (-0.64 %) and the
// tripwire set but slowed the 855 set (geomean x1.019, 177 slower, worst x1.32, vector kernels): the pre-RA passes'
// use of it is a separate change, not taken. B1 needs it post-RA (scheduler DAG + packer = bundler.py's rule).
bool APARAInstrInfo::areMemAccessesTriviallyDisjoint(const MachineInstr &A, const MachineInstr &B) const {
  const MachineFunction *MF = A.getMF();
  if (NoTrivialDisjoint || !MF || !MF->getProperties().hasProperty(MachineFunctionProperties::Property::NoVRegs))
    return false;
  return APARABundleRules::disjointSameBase(A, B);
}

// B10 (2026-11-18): LLVM's MachinePipeliner (Swing Modulo Scheduling) on APARA's single-block loops, ARM's t2Bcc
// scheme: the loop branch `BCC t, cc, loop` and the instruction defining t (LSR's down-counter `t = t' - step`) are
// not pipelined (kept in stage 0), so every prologue stage has its own copy of t, and the branch to the matching
// epilogue tests that copy with the reversed condition (the loop is rotated: its body runs at least once). No trip
// count rewrite is needed. Loops with a call are left alone.
namespace {
static cl::opt<bool> SWPGate("apara-swp-gate", cl::init(true),
                             cl::desc("APARA B10: profitability gate for software pipelining"));
static cl::opt<unsigned> SWPAssumeTC("apara-swp-assume-tc", cl::init(0),
    cl::desc("APARA B10 experiment: trip count the profitability gate assumes when it cannot prove one (0 = payback rule)"));
static cl::opt<bool> SWPL0Disjoint("apara-swp-l0-disjoint", cl::init(false),
    cl::desc("APARA B10: the unpipelined height ignores order edges between provably disjoint memory accesses"));
static cl::opt<bool> SWPMaxLive("apara-swp-maxlive", cl::init(false),
    cl::desc("APARA B10: count registers of a pipelined kernel as modulo MaxLive (values live at the same kernel "
             "cycle) instead of summing every value's II-windows (measured: estimate 46, real kernel 0 spills)"));
static cl::opt<bool> SWPSpillCost("apara-swp-spill-cost", cl::init(false),
    cl::desc("APARA B10: kernels above 28 live words are judged with the II stretched by their spill stores / reloads"));
static cl::opt<bool> SWPReport("apara-swp-report", cl::init(false), cl::desc("APARA B10: print each gate decision"));

class APARAPipelinerLoopInfo : public TargetInstrInfo::PipelinerLoopInfo {
  MachineInstr *EndLoop, *Counter;
  const TargetInstrInfo *TII;

  // the loop's trip count when the counter starts at a constant: `t = phi(K, t'), t' = t - step, branch t' != 0`
  std::optional<int64_t> tripCount() const {
    const MachineFunction &MF = *EndLoop->getMF();
    const MachineRegisterInfo &MRI = MF.getRegInfo();
    if (Counter->getOpcode() != APARA::ADDri || !Counter->getOperand(1).isReg() || !Counter->getOperand(2).isImm())
      return std::nullopt;
    int64_t Step = -Counter->getOperand(2).getImm();
    MachineInstr *Phi = Counter->getOperand(1).getReg().isVirtual() ? MRI.getVRegDef(Counter->getOperand(1).getReg()) : nullptr;
    if (Step <= 0 || !Phi || !Phi->isPHI())
      return std::nullopt;
    for (unsigned K = 1; K + 1 < Phi->getNumOperands(); K += 2) {
      if (Phi->getOperand(K + 1).getMBB() == EndLoop->getParent())
        continue;
      Register In = Phi->getOperand(K).getReg();
      MachineInstr *D = In.isVirtual() ? MRI.getVRegDef(In) : nullptr;
      int64_t V;
      if (D && D->getOpcode() == APARA::ADDri && D->getOperand(1).getReg() == APARA::R0)
        V = D->getOperand(2).getImm();
      else if (D && D->getOpcode() == APARA::SETi && D->getOperand(1).getImm() == 0)
        V = D->getOperand(2).getImm();
      else
        return std::nullopt;
      if (V <= 0 || V % Step)
        return std::nullopt;
      return V / Step;
    }
    return std::nullopt;
  }

  // pre-RA twin of APARABundleRules::disjointSameBase: [base + off] accesses with the SAME virtual base register and
  // constant offsets whose byte ranges do not overlap (the hook proper answers only after register allocation)
  static bool disjointVirtual(const MachineInstr &A, const MachineInstr &B) {
    auto Acc = [](const MachineInstr &M, Register &Base, int64_t &Off, int64_t &W) {
      if (M.getNumOperands() < 3 || !M.getOperand(1).isReg() || !M.getOperand(2).isImm() || !M.hasOneMemOperand() ||
          M.hasOrderedMemoryRef())
        return false;
      const MachineMemOperand *MMO = *M.memoperands_begin();
      Base = M.getOperand(1).getReg();
      Off = M.getOperand(2).getImm();
      W = int64_t(MMO->getSize());
      return W > 0;
    };
    Register BA, BB;
    int64_t OA, OB, WA, WB;
    if (!Acc(A, BA, OA, WA) || !Acc(B, BB, OB, WB) || BA != BB || !BA.isVirtual())
      return false;
    return OA + WA <= OB || OB + WB <= OA;
  }

public:
  APARAPipelinerLoopInfo(MachineInstr *E, MachineInstr *C, const TargetInstrInfo *T) : EndLoop(E), Counter(C), TII(T) {}
  bool shouldIgnoreForPipelining(const MachineInstr *MI) const override { return MI == EndLoop || MI == Counter; }
  // M3 (2026-11-18): profitability from the machine model and the loop's own facts. Unpipelined, an iteration takes
  // L0 bundles: the larger of its dependence height and its resource bounds (8 instructions, 4 loads / stores,
  // 1 divide per bundle; every result one bundle later). Pipelined with II and S stages, TC iterations take
  // (TC + S - 1) * II bundles plus one branch bundle per prologue and per epilogue stage. Taken when cheaper for the
  // known trip count; with an unknown trip count only when it pays back within S iterations (fewer never reach the
  // kernel). Register pressure is LLVM's own check (-pipeliner-register-pressure, set with -apara-swp).
  bool shouldUseSchedule(SwingSchedulerDAG &SSD, SMSchedule &SMS) override {
    int II = SMS.getInitiationInterval(), S = SMS.getMaxStageCount() + 1;
    unsigned N = 0, Mem = 0, Div = 0, Height = 0;
    // dependence height in BUNDLES with the packer's distances (APARAPostSched): data / output 1, plain WAR 0,
    // store -> access 1, other memory order 0; within one iteration (forward edges)
    std::vector<unsigned> H(SSD.SUnits.size(), 1);
    std::vector<int> NextOnPath(SSD.SUnits.size(), -1), KindOnPath(SSD.SUnits.size(), -1);
    for (int K = int(SSD.SUnits.size()) - 1; K >= 0; --K) {
      SUnit &SU = SSD.SUnits[K];
      const MachineInstr *A = SU.getInstr();
      if (!A)
        continue;
      for (const SDep &E : SU.Succs) {
        SUnit *S = E.getSUnit();
        if (S->isBoundaryNode() || S->NodeNum <= SU.NodeNum || S->NodeNum >= H.size())
          continue;
        unsigned D = 1;
        if (E.getKind() == SDep::Anti)
          D = 0;
        else if (E.getKind() == SDep::Order) {
          D = (A->mayStore() && !A->isCall()) ? 1 : 0;
          // -apara-swp-l0-disjoint: the packer (APARAPostSched) orders two accesses only when they may overlap;
          // the pipeliner's DAG keeps conservative order edges between provably disjoint ones ([r+0] / [r+8])
          if (D && SWPL0Disjoint && S->getInstr() && (S->getInstr()->mayLoad() || S->getInstr()->mayStore()) &&
              disjointVirtual(*A, *S->getInstr()))
            D = 0;
        }
        if (H[S->NodeNum] + D > H[K]) {
          H[K] = H[S->NodeNum] + D;
          NextOnPath[K] = int(S->NodeNum);
          KindOnPath[K] = int(E.getKind());
        }
      }
    }
    for (SUnit &SU : SSD.SUnits) {
      const MachineInstr *MI = SU.getInstr();
      if (!MI || MI->isPHI() || MI == EndLoop)
        continue;
      ++N;
      Mem += (MI->mayLoad() || MI->mayStore());
      Div += MI->getOpcode() == APARA::SDIVrr || MI->getOpcode() == APARA::UDIVrr;
      if (SU.NodeNum < H.size())
        Height = std::max(Height, H[SU.NodeNum]);
    }
    int64_t L0 = std::max<int64_t>({Height, (N + 7) / 8, (Mem + 3) / 4, Div, 1});
    if (SWPReport && getenv("APARA_SWP_PATH")) {
      int Start = -1;
      for (unsigned K = 0; K < H.size(); ++K)
        if (SSD.SUnits[K].getInstr() && (Start < 0 || H[K] > H[Start]))
          Start = int(K);
      static const char *KN[] = {"data", "anti", "output", "order"};
      for (int K = Start, Steps = 0; K >= 0 && Steps < 40; K = NextOnPath[K], ++Steps) {
        errs() << "  path h" << H[K] << " " << (KindOnPath[K] >= 0 ? KN[KindOnPath[K]] : "end") << " : ";
        SSD.SUnits[K].getInstr()->print(errs(), true, false, false, false);
      }
    }
    // register words live in the pipelined loop (28 pool registers; LLVM's -pipeliner-register-pressure missed
    // $u256 quads kept across stages, measured: a 2-stage kernel spilled): every loop value needs its width in
    // 64-bit words for each II-window it is live in; loop-invariant inputs count once
    const MachineFunction &MF = *EndLoop->getMF();
    const MachineRegisterInfo &MRI = MF.getRegInfo();
    const TargetRegisterInfo *TRI = MF.getSubtarget().getRegisterInfo();
    const MachineBasicBlock *LB = EndLoop->getParent();
    auto Words = [&](Register R) { return std::max<unsigned>(1u, unsigned(TRI->getRegSizeInBits(*MRI.getRegClass(R)) / 64)); };
    unsigned Live = 0;
    std::vector<unsigned> Occ(std::max(II, 1), 0);
    std::set<Register> Inv;
    for (SUnit &SU : SSD.SUnits) {
      const MachineInstr *MI = SU.getInstr();
      if (!MI)
        continue;
      for (const MachineOperand &O : MI->uses())
        if (O.isReg() && O.getReg().isVirtual()) {
          const MachineInstr *D = MRI.getVRegDef(O.getReg());
          if (D && D->getParent() != LB)
            Inv.insert(O.getReg());
        }
      int C0 = SMS.cycleScheduled(&SU);
      for (const MachineOperand &O : MI->defs()) {
        if (!O.isReg() || !O.getReg().isVirtual())
          continue;
        int Last = C0 + 1;
        for (const MachineInstr &U : MRI.use_nodbg_instructions(O.getReg())) {
          if (U.getParent() != LB)
            continue;
          if (U.isPHI()) {
            Last = std::max(Last, C0 + II);
            continue;
          }
          if (SUnit *USU = SSD.getSUnit(const_cast<MachineInstr *>(&U)))
            Last = std::max<int>(Last, int(SMS.cycleScheduled(USU)));
        }
        Live += Words(O.getReg()) * ((Last - C0 + II - 1) / II);
        // modulo MaxLive (Rau): the value holds a register from the bundle after its write (C0 + 1) up to its last
        // read (APARA reads operands before writes, so a read in bundle Last frees it for a write in Last)
        for (int T = C0 + 1; T <= Last; ++T)
          Occ[((T % II) + II) % II] += Words(O.getReg());
      }
    }
    for (Register R : Inv)
      Live += Words(R);
    if (SWPMaxLive) {
      unsigned InvW = 0;
      for (Register R : Inv)
        InvW += Words(R);
      unsigned Peak = 0;
      for (unsigned V : Occ)
        Peak = std::max(Peak, V);
      if (SWPReport)
        errs() << "apara-swp maxlive: old estimate " << Live << " -> modulo MaxLive " << Peak + InvW << " (" << Peak
               << " loop values + " << InvW << " invariant words)\n";
      Live = Peak + InvW;
    }
    // (archived 2026-12-05: -apara-swp-spill-rule, a strict subset of the spill cost rule below -- where it
    // accepted, II_eff == II; macros_exp/audit/switch_review/archived_code)
    bool Fits = Live <= APARAFacts::PoolRegs;
    // Spill COST rule (2026-11-23, opt-in -apara-swp-spill-cost; measured: spills that do not fit idle lanes still
    // paid -- row_score_weights +159 spills, -22 % ticks): excess live words cost a store + a reload each and stretch
    // the kernel instead of forbidding it: II_eff = max(II, ceil((Mem + 2E) / 4), ceil((N + 2E) / 8)); the usual
    // time comparison below then decides with II_eff.
    if (!Fits && SWPSpillCost) {
      int64_t E = int64_t(Live) - APARAFacts::PoolRegs;
      int64_t IIe = std::max<int64_t>({int64_t(II), (int64_t(Mem) + 2 * E + 3) / 4, (int64_t(N) + 2 * E + 7) / 8});
      if (SWPReport)
        errs() << "apara-swp spill cost: excess " << E << " II " << II << " -> II_eff " << IIe << " (L0 " << L0 << ")\n";
      II = int(IIe);
      Fits = true;
    }
    std::optional<int64_t> TC = tripCount();
    // experiment (2026-11-23, -apara-swp-assume-tc=K): with an unknown trip count, judge as if the loop ran K
    // iterations instead of requiring payback within S iterations (the payback rule refused e.g. syrk's inner loops,
    // live 14-15, whose real trip counts are large: gate off gave -41 %)
    if (!TC && SWPAssumeTC > 0)
      TC = int64_t(SWPAssumeTC);
    bool Take;
    int64_t Extra = int64_t(S - 1) * II + 2 * (S - 1);              // fill + drain + their branch bundles
    if (!Fits)
      Take = false;
    else if (S <= 1)
      Take = II < L0;                                             // one stage: only a denser kernel helps
    else if (TC)
      Take = (*TC + S - 1) * II + 2 * (S - 1) < *TC * L0;
    else
      Take = L0 > II && Extra <= int64_t(S) * (L0 - II);          // pays back within S iterations
    if (SWPReport)
      errs() << "apara-swp " << EndLoop->getMF()->getName() << " bb" << EndLoop->getParent()->getNumber() << ": II "
             << II << " stages " << S << " L0 " << L0 << " (height " << Height << " N " << N << " mem " << Mem << ")" << " live " << Live << " TC " << (TC ? std::to_string(*TC) : "?") << " -> "
             << (Take ? "pipeline" : "keep") << (SWPGate ? "" : " (gate off)") << "\n";
    return !SWPGate || Take;
  }
  std::optional<bool> createTripCountGreaterCondition(int, MachineBasicBlock &,
                                                      SmallVectorImpl<MachineOperand> &Cond) override {
    Cond.push_back(EndLoop->getOperand(0));
    Cond.push_back(EndLoop->getOperand(1));
    if (EndLoop->getOperand(2).getMBB() == EndLoop->getParent())
      TII->reverseBranchCondition(Cond);           // branch to the epilogue when the loop would exit
    return {};
  }
  void setPreheader(MachineBasicBlock *) override {}
  void adjustTripCount(int) override {}
  void disposed() override {}
};
} // namespace

std::unique_ptr<TargetInstrInfo::PipelinerLoopInfo>
APARAInstrInfo::analyzeLoopForPipelining(MachineBasicBlock *LoopBB) const {
  MachineBasicBlock::iterator I = LoopBB->getFirstTerminator();
  if (I == LoopBB->end() || I->getOpcode() != APARA::BCC || !I->getOperand(0).isReg())
    return nullptr;
  Register T = I->getOperand(0).getReg();
  MachineInstr *Def = nullptr;
  for (MachineInstr &L : LoopBB->instrs()) {
    if (L.isCall() || L.isInlineAsm())
      return nullptr;
    if (L.definesRegister(T))
      Def = &L;
  }
  if (!Def || Def->isPHI())
    return nullptr;
  return std::make_unique<APARAPipelinerLoopInfo>(&*I, Def, this);
}

// Q5 (2026-11-18): EarlyIfConversion (LLVM) with APARA's $cmov. Cond = {test register, cc} from analyzeBranch
// ("branch to TBB when test cc 0"); Dst = Cond ? TrueReg : FalseReg is `$cmov ? ($i64) test cc Dst TrueReg` with Dst
// starting as FalseReg (CMOV: rd tied to the false value). The $cmov writes its ($i64) test register back unchanged.
bool APARAInstrInfo::canInsertSelect(const MachineBasicBlock &MBB, ArrayRef<MachineOperand> Cond, Register DstReg,
                                     Register TrueReg, Register FalseReg, int &CondCycles, int &TrueCycles,
                                     int &FalseCycles) const {
  if (Cond.size() != 2 || !Cond[0].isReg())
    return false;
  if (APARACC::width(Cond[1].getImm()))
    return false;                                  // a typed test: $cmov stays ($i64) (typed cmov writes back)
  const MachineRegisterInfo &MRI = MBB.getParent()->getRegInfo();
  for (Register R : {DstReg, TrueReg, FalseReg})
    if (!R.isVirtual() || MRI.getRegClass(R) != &APARA::GPRRegClass)
      return false;
  CondCycles = 0;
  TrueCycles = FalseCycles = 1;
  return true;
}

void APARAInstrInfo::insertSelect(MachineBasicBlock &MBB, MachineBasicBlock::iterator I, const DebugLoc &DL,
                                  Register DstReg, ArrayRef<MachineOperand> Cond, Register TrueReg,
                                  Register FalseReg) const {
  BuildMI(MBB, I, DL, get(APARA::CMOV), DstReg)
      .addReg(FalseReg)
      .addReg(Cond[0].getReg())
      .addImm(Cond[1].getImm())
      .addReg(TrueReg);
}

bool APARAInstrInfo::isAssociativeAndCommutative(const MachineInstr &Inst, bool Invert) const {
  if (Invert)
    return false;
  switch (Inst.getOpcode()) {
  case APARA::ADDrr: case APARA::MULrr: case APARA::ANDrr: case APARA::ORrr: case APARA::XORrr:
    return true;
  default:
    return false;
  }
}

// ---- item 1 (2026-11-19): late immediate folding (LLVM PeepholeOptimizer::foldImmediate) --------------------
cl::opt<bool> APARAFoldImm("apara-fold-imm", cl::init(true),
                           cl::desc("APARA: fold `+ r $r0 imm10` constants into & | ^ * uses after MachineCombiner"));

bool APARAInstrInfo::getConstValDefinedInReg(const MachineInstr &MI, const Register Reg, int64_t &ImmVal) const {
  if (MI.getOpcode() != APARA::ADDri || !MI.getOperand(0).isReg() || MI.getOperand(0).getReg() != Reg ||
      !MI.getOperand(1).isReg() || MI.getOperand(1).getReg() != APARA::R0 || !MI.getOperand(2).isImm())
    return false;
  ImmVal = MI.getOperand(2).getImm();
  return true;
}

bool APARAInstrInfo::FoldImmediate(MachineInstr &UseMI, MachineInstr &DefMI, Register Reg,
                                   MachineRegisterInfo *MRI) const {
  int64_t C;
  if (!APARAFoldImm || !getConstValDefinedInReg(DefMI, Reg, C) || !isInt<10>(C))
    return false;
  unsigned NewOpc;
  switch (UseMI.getOpcode()) {
  case APARA::ANDrr: NewOpc = APARA::ANDri; break;
  case APARA::ORrr:  NewOpc = APARA::ORri; break;
  case APARA::XORrr: NewOpc = APARA::XORri; break;
  case APARA::MULrr: NewOpc = APARA::MULri; break;
  default: return false;
  }
  MachineOperand &A = UseMI.getOperand(1), &B = UseMI.getOperand(2);
  if (!A.isReg() || !B.isReg())
    return false;
  Register Other;
  if (B.getReg() == Reg && A.getReg() != Reg)
    Other = A.getReg();
  else if (A.getReg() == Reg && B.getReg() != Reg)
    Other = B.getReg();                               // commutative
  else
    return false;
  bool OtherKill = (A.getReg() == Other ? A : B).isKill();
  UseMI.setDesc(get(NewOpc));
  UseMI.getOperand(1).setReg(Other);
  UseMI.getOperand(1).setIsKill(OtherKill);
  UseMI.removeOperand(2);
  UseMI.addOperand(MachineOperand::CreateImm(C));
  if (MRI->use_nodbg_empty(Reg))
    DefMI.eraseFromParent();
  return true;
}
