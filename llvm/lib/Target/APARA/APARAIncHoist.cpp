//===-- APARAIncHoist.cpp - post-RA offset update across in-place increments ---===//
// Completion work (2026-11-20). An in-place increment `+ rX ($i64) rX C` that follows loads / stores using rX as their
// base ([rX + off]) must, on APARA, wait until the bundle AFTER the last of them (a non-memory write of a register a
// $ld / $st of the same bundle reads is illegal: MemPhase). In a loop body this pushes the increment -- and the
// branch behind it -- into extra bundles. The technique is Hexagon's packetizer "offset update"
// (HexagonPacketizerList::updateOffset): the increment moves above those accesses and each of them uses the new
// value with offset off - C. Same addresses, same values; the WAR ordering becomes a RAW one the scheduler can
// place early. Conditions (else nothing changes): the crossed instructions are loads / stores of the [reg + imm10]
// form whose ONLY use of rX is the base and whose new offset fits imm10; anything else touching rX (a non-memory
// reader, a [reg + reg] access, a store of rX's value, a call, a terminator) stops the move. Ordering stays sound:
// accesses using the old value precede the increment, accesses using the new value follow it (register
// dependences), whatever the alias rules say.
// Per-site decision (plan 3g): moving the increment makes the crossed accesses wait for it, which lengthens a block
// whose accesses start its critical chain (PolyBench trmm: load -> mul -> add -> store, +1 bundle). Each candidate
// is therefore list-scheduled both ways with APARA's bundle rules (8 slots, 4 memory lanes, 1 divide, RAW / WAW one
// bundle, WAR same bundle except a $ld / $st reader, store -> access one bundle unless same base + disjoint bytes,
// the control transfer last) and moved only when that strictly saves bundles.
// -apara-inc-hoist (default on with the post-RA scheduler).
//===----------------------------------------------------------------------===//
#include "APARA.h"
#include "APARAInstrInfo.h"
#include "APARABundleRules.h"
#include "llvm/CodeGen/MachineFunctionPass.h"
#include "llvm/CodeGen/TargetRegisterInfo.h"
#include "llvm/Support/CommandLine.h"

using namespace llvm;

static cl::opt<bool> IncHoist("apara-inc-hoist", cl::init(true),
                              cl::desc("APARA: move in-place increments above [reg + imm] accesses (offset update)"));

namespace {
class APARAIncHoist : public MachineFunctionPass {
public:
  static char ID;
  APARAIncHoist() : MachineFunctionPass(ID) {}
  StringRef getPassName() const override { return "APARA offset update across increments"; }
  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.setPreservesCFG();
    MachineFunctionPass::getAnalysisUsage(AU);
  }
  MachineFunctionProperties getRequiredProperties() const override {
    return MachineFunctionProperties().set(MachineFunctionProperties::Property::NoVRegs);
  }
  bool runOnMachineFunction(MachineFunction &MF) override;

private:
  const TargetRegisterInfo *TRI = nullptr;
  // [rX + imm] access whose only reference to rX is the base operand (operand 1, imm operand 2)
  bool crossable(const MachineInstr &J, Register X, int64_t C) const {
    if (!(J.mayLoad() || J.mayStore()) || J.isCall() || J.hasUnmodeledSideEffects() || J.getNumExplicitOperands() < 3)
      return false;
    const MachineOperand &B = J.getOperand(1), &Off = J.getOperand(2);
    if (!B.isReg() || B.getReg() != X || !Off.isImm() || !isInt<10>(Off.getImm() - C))
      return false;
    for (unsigned K = 0, E = J.getNumOperands(); K != E; ++K) {
      const MachineOperand &O = J.getOperand(K);
      if (K != 1 && O.isReg() && O.getReg().isPhysical() && TRI->regsOverlap(O.getReg(), X))
        return false;
    }
    return true;
  }
  bool touches(const MachineInstr &J, Register X) const {
    if (J.isCall() || J.isTerminator() || J.isInlineAsm() || J.hasUnmodeledSideEffects())
      return true;
    for (const MachineOperand &O : J.operands())
      if (O.isReg() && O.getReg().isPhysical() && TRI->regsOverlap(O.getReg(), X))
        return true;
    return false;
  }
};
char APARAIncHoist::ID = 0;
} // namespace


// bundles a list schedule of Seq takes (height priority, as APARAPostSched). Off: offset overrides for crossed
// accesses; Side: +1 for accesses after the increment's new position (their base holds the new value).
static unsigned simulate(ArrayRef<MachineInstr *> Seq, const TargetRegisterInfo *TRI) {
  unsigned N = Seq.size();
  std::vector<SmallVector<std::pair<unsigned, unsigned>, 8>> Pred(N);   // (pred, latency)
  auto regsOf = [&](const MachineInstr &MI, SmallVectorImpl<Register> &R, SmallVectorImpl<Register> &W) {
    for (const MachineOperand &O : MI.operands())
      if (O.isReg() && O.getReg().isPhysical() && O.getReg() != APARA::R0) {
        if (O.isDef())
          W.push_back(O.getReg());
        if (O.readsReg())
          R.push_back(O.getReg());
      }
  };
  std::vector<SmallVector<Register, 4>> Rd(N), Wr(N);
  for (unsigned I = 0; I < N; ++I)
    regsOf(*Seq[I], Rd[I], Wr[I]);
  auto ov = [&](ArrayRef<Register> A, ArrayRef<Register> B) {
    for (Register X : A)
      for (Register Y : B)
        if (TRI->regsOverlap(X, Y))
          return true;
    return false;
  };
  for (unsigned I = 0; I < N; ++I)
    for (unsigned J = 0; J < I; ++J) {
      const MachineInstr &A = *Seq[J], &B = *Seq[I];
      int Lat = -1;
      if (ov(Wr[J], Rd[I]) || ov(Wr[J], Wr[I]))
        Lat = 1;                                          // RAW / WAW
      else if (ov(Rd[J], Wr[I]))
        Lat = APARABundleRules::isMem(A) && !APARABundleRules::isMem(B) ? 1 : 0;   // WAR
      if (APARABundleRules::isMem(A) && APARABundleRules::isMem(B) && (A.mayStore() || B.mayStore()) &&
          !APARABundleRules::disjointSameBase(A, B))
        Lat = std::max(Lat, A.mayStore() ? 1 : 0);        // store -> access later; load -> store same bundle ok
      if (APARABundleRules::isCtrl(B))
        Lat = std::max(Lat, 0);
      if (Lat >= 0)
        Pred[I].push_back({J, unsigned(Lat)});
    }
  std::vector<unsigned> H(N, 1);
  std::vector<SmallVector<std::pair<unsigned, unsigned>, 8>> Succ(N);
  for (unsigned I = 0; I < N; ++I)
    for (auto [J, L] : Pred[I])
      Succ[J].push_back({I, L});
  for (unsigned I = N; I-- > 0;)
    for (auto [S, L] : Succ[I])
      H[I] = std::max(H[I], H[S] + L);
  std::vector<int> T(N, -1);
  unsigned Left = N, Bundles = 0;
  for (int t = 0; Left; ++t) {
    unsigned Cnt = 0, Mem = 0, Div = 0;
    bool Progress = true;
    while (Progress) {
      Progress = false;
      int Best = -1;
      for (unsigned I = 0; I < N; ++I) {
        if (T[I] >= 0)
          continue;
        bool Ready = true;
        for (auto [J, L] : Pred[I])
          if (T[J] < 0 || T[J] + int(L) > t)
            Ready = false;
        const MachineInstr &MI = *Seq[I];
        if (!Ready || Cnt == 8 || (APARABundleRules::isMem(MI) && Mem == 4) || (APARABundleRules::isDiv(MI) && Div) ||
            (APARABundleRules::isCtrl(MI) && Left > 1))
          continue;
        if (Best < 0 || H[I] > H[Best])
          Best = I;
      }
      if (Best >= 0) {
        T[Best] = t;
        --Left;
        ++Cnt;
        Mem += APARABundleRules::isMem(*Seq[Best]);
        Div += APARABundleRules::isDiv(*Seq[Best]);
        Progress = true;
      }
    }
    if (Cnt)
      Bundles = t + 1;
    if (t > int(4 * N + 8))
      break;                                              // safety
  }
  return Bundles;
}

bool APARAIncHoist::runOnMachineFunction(MachineFunction &MF) {
  if (!IncHoist || !APARAPostSched || skipFunction(MF.getFunction()))
    return false;
  TRI = MF.getSubtarget().getRegisterInfo();
  bool Changed = false;
  for (MachineBasicBlock &MBB : MF) {
    SmallVector<MachineInstr *, 8> Incs;
    for (MachineInstr &MI : MBB)
      if (MI.getOpcode() == APARA::ADDri && MI.getOperand(0).isReg() && MI.getOperand(1).isReg() &&
          MI.getOperand(0).getReg() == MI.getOperand(1).getReg() && MI.getOperand(1).getReg() != APARA::R0 &&
          MI.getOperand(2).isImm() && APARA::GPRRegClass.contains(MI.getOperand(0).getReg()))
        Incs.push_back(&MI);
    for (MachineInstr *Inc : Incs) {
      Register X = Inc->getOperand(0).getReg();
      int64_t C = Inc->getOperand(2).getImm();
      SmallVector<MachineInstr *, 8> Crossed;
      MachineInstr *Dest = nullptr;                    // move Inc before this instruction
      // walk backwards from the instruction just before Inc (explicit prev: no reverse-iterator off-by-one)
      for (MachineBasicBlock::iterator It = Inc->getIterator(); It != MBB.begin();) {
        MachineInstr &J = *--It;
        if (J.isDebugInstr())
          continue;
        if (crossable(J, X, C)) {
          Crossed.push_back(&J);
          Dest = &J;
          continue;
        }
        if (touches(J, X))
          break;
      }
      if (Crossed.empty())
        continue;
      // per-site decision: schedule the block both ways
      SmallVector<MachineInstr *, 64> Seq;
      for (MachineInstr &MI : MBB)
        if (!MI.isDebugInstr())
          Seq.push_back(&MI);
      if (Seq.size() > 400)
        continue;                                         // compile-time bound for very long blocks
      unsigned Before = simulate(Seq, TRI);
      for (MachineInstr *J : Crossed)
        J->getOperand(2).setImm(J->getOperand(2).getImm() - C);
      MBB.splice(Dest->getIterator(), &MBB, Inc->getIterator());
      Seq.clear();
      for (MachineInstr &MI : MBB)
        if (!MI.isDebugInstr())
          Seq.push_back(&MI);
      unsigned After = simulate(Seq, TRI);
      if (After >= Before) {                              // no saving: undo
        MachineBasicBlock::iterator Back = std::next(Crossed.front()->getIterator());
        MBB.splice(Back, &MBB, Inc->getIterator());
        for (MachineInstr *J : Crossed)
          J->getOperand(2).setImm(J->getOperand(2).getImm() + C);
        continue;
      }
      for (MachineInstr *J : Crossed) {
        J->getOperand(1).setIsKill(false);
      }
      Inc->getOperand(1).setIsKill(false);
      Changed = true;
    }
  }
  return Changed;
}

FunctionPass *llvm::createAPARAIncHoist() { return new APARAIncHoist(); }
