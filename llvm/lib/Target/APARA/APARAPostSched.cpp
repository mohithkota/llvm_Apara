//===-- APARAPostSched.cpp - post-RA bundle-aware list scheduling (B1) -----===//
// llvm_frontend_complier B1 (2026-11-18). A MachineSchedStrategy for LLVM's post-RA MachineScheduler (ScheduleDAGMI,
// top-down) that orders each region the way compiler/bundler.py `_schedule_block` does: it mirrors the open bundle
// and, among the READY instructions (every predecessor scheduled, LLVM's dependence graph with alias analysis),
// picks one that may JOIN the bundle under the packer's rules (APARABundleRules, the same rules APARAPacketizer
// applies afterwards), ranked by remaining dependence height in BUNDLES (an edge the packer lets share a bundle --
// plain WAR, load -> store -- counts 0, bundler.py R30.7 `_edge_distance`), then by successor count, then program
// order (R20.42 priority F). When none fits, the bundle is closed and the highest-ranked ready instruction opens the
// next. The first version used LLVM's PostGenericScheduler: correct, but x1.135 slower than bundler.py on the fixed
// 192 (it does not know which instructions may share a bundle).
//===----------------------------------------------------------------------===//
#include "APARA.h"
#include "APARABundleRules.h"
#include "llvm/CodeGen/MachineScheduler.h"
#include "llvm/Support/CommandLine.h"

using namespace llvm;

static cl::opt<bool> APARASchedMulti("apara-sched-multi", cl::init(true),
    cl::desc("APARA: per region, keep the list-scheduling priority whose dry run opens the fewest bundles"));
static cl::opt<bool> APARAPostSchedTie("apara-sched-tie", cl::init(true),
    cl::desc("APARA: a lane bound equal to the dependence height counts as resource-bound"));

namespace {
class APARABundleStrategy : public MachineSchedStrategy {
  ScheduleDAGMI *DAG = nullptr;
  AAResults *AA;
  std::unique_ptr<APARABundleRules> Rules;
  std::vector<SUnit *> Ready;
  std::vector<unsigned> Height, NSucc;
  SmallVector<const MachineInstr *, 8> Open;
  // C3 (2026-11-18): remaining work per lane in the region (divide 1 per bundle, load/store 4, any 8)
  unsigned RemDiv = 0, RemMem = 0, RemAll = 0;
  enum Res { None, Div, Mem, All } Critical = None;
  static bool usesRes(const MachineInstr &MI, Res R) {
    return R == Div ? APARABundleRules::isDiv(MI) : R == Mem ? APARABundleRules::isMem(MI) : R == All;
  }
  // the lane whose remaining work bounds the region more than the dependence height of the ready instructions.
  // Mode (item 1, 2026-11-19): 0 a tie counts as resource-bound, 1 a tie is height-bound (B1 rule), 2 the largest
  // lane bound is critical whenever it exceeds 1 bundle (resource first)
  Res critical(ArrayRef<SUnit *> R, unsigned D, unsigned M, unsigned A, unsigned Mode) const {
    unsigned MaxH = 0;
    for (SUnit *SU : R)
      MaxH = std::max(MaxH, Height[SU->NodeNum]);
    unsigned BDiv = D, BMem = (M + 3) / 4, BAll = (A + 7) / 8;
    unsigned B = std::max({BDiv, BMem, BAll});
    bool None = Mode == 1 ? B <= MaxH : Mode == 2 ? B <= 1 : B < MaxH;
    return None ? Res::None : B == BDiv ? Div : B == BMem ? Mem : All;
  }
  void updateCritical() { Critical = critical(Ready, RemDiv, RemMem, RemAll, Mode); }
  unsigned Mode = 0;
  // dry run of the list schedule under one Mode: the number of bundles it opens (same ready rule as ScheduleDAGMI
  // top-down: an instruction is ready when all its non-weak predecessors are scheduled)
  unsigned simulate(unsigned Md) {
    unsigned N = DAG->SUnits.size();
    std::vector<unsigned> Left(N, 0);
    std::vector<SUnit *> R;
    for (SUnit &SU : DAG->SUnits) {
      for (const SDep &E : SU.Preds)
        if (!E.isWeak() && !E.getSUnit()->isBoundaryNode())
          ++Left[SU.NodeNum];
      if (!Left[SU.NodeNum])
        R.push_back(&SU);
    }
    unsigned D = RemDiv, M = RemMem, A = RemAll, Bundles = 0;
    SmallVector<const MachineInstr *, 8> O;
    while (!R.empty()) {
      Res C = critical(R, D, M, A, Md);
      SUnit *Best = nullptr;
      for (SUnit *SU : R)
        if (Rules->fits(O, *SU->getInstr()) && (!Best || better(SU, Best, C, Md)))
          Best = SU;
      if (!Best) {
        O.clear();
        for (SUnit *SU : R)
          if (!Best || better(SU, Best, C, Md))
            Best = SU;
      }
      if (O.empty())
        ++Bundles;
      R.erase(llvm::find(R, Best));
      const MachineInstr &MI = *Best->getInstr();
      O.push_back(&MI);
      D -= APARABundleRules::isDiv(MI);
      M -= APARABundleRules::isMem(MI);
      --A;
      for (const SDep &E : Best->Succs)
        if (!E.isWeak() && !E.getSUnit()->isBoundaryNode() && !--Left[E.getSUnit()->NodeNum])
          R.push_back(E.getSUnit());
    }
    return Bundles;
  }

  static unsigned dist(const SUnit &SU, const SDep &D) {
    const MachineInstr &A = *SU.getInstr(), &B = *D.getSUnit()->getInstr();
    switch (D.getKind()) {
    case SDep::Data:
    case SDep::Output:
      return 1;
    case SDep::Anti:                     // WAR shares a bundle, except a $ld/$st reader with a non-memory writer
      // and a $cmov's test register, which the $cmov writes back (bundler.py _edge_distance: _cmov_check)
      if (A.getOpcode() == APARA::CMOV && A.getOperand(2).isReg() && B.modifiesRegister(A.getOperand(2).getReg(), nullptr))
        return 1;
      return APARABundleRules::isMem(A) && !APARABundleRules::isMem(B) ? 1 : 0;
    case SDep::Order:
      if (APARABundleRules::isCtrl(A))
        return 1;
      return APARABundleRules::isMem(A) && A.mayStore() && APARABundleRules::isMem(B) &&
                     !APARABundleRules::disjointSameBase(A, B)
                 ? 1
                 : 0;                                                    // store -> access: later bundle
    }
    return 1;
  }
  bool better(SUnit *A, SUnit *B) const { return better(A, B, Critical, Mode); }
  // Mode 3 / 4: as Mode 0, but two instructions of the critical lane are ranked by program order (3) or lower
  // height first (4): which of them takes the lane now changes what is ready for the next bundle's lanes
  bool better(SUnit *A, SUnit *B, Res Critical, unsigned Md) const {
    if (Critical == Div || Critical == Mem) {      // resource-bound region: keep the bottleneck lane busy
      bool UA = usesRes(*A->getInstr(), Critical), UB = usesRes(*B->getInstr(), Critical);
      if (UA != UB)
        return UA;
      if (UA && Md == 3)
        return A->NodeNum < B->NodeNum;
      if (UA && Md == 4 && Height[A->NodeNum] != Height[B->NodeNum])
        return Height[A->NodeNum] < Height[B->NodeNum];
    }
    if (Height[A->NodeNum] != Height[B->NodeNum])
      return Height[A->NodeNum] > Height[B->NodeNum];
    if (NSucc[A->NodeNum] != NSucc[B->NodeNum])
      return NSucc[A->NodeNum] > NSucc[B->NodeNum];
    return A->NodeNum < B->NodeNum;
  }

public:
  APARABundleStrategy(const MachineSchedContext *C) : AA(C->AA) {}
  void initialize(ScheduleDAGMI *D) override {
    DAG = D;
    Ready.clear();
    Open.clear();
    Rules = std::make_unique<APARABundleRules>(D->TRI, AA);
    unsigned N = DAG->SUnits.size();
    RemDiv = RemMem = RemAll = 0;
    for (SUnit &SU : DAG->SUnits)
      if (const MachineInstr *MI = SU.getInstr()) {
        RemDiv += APARABundleRules::isDiv(*MI);
        RemMem += APARABundleRules::isMem(*MI);
        ++RemAll;
      }
    Height.assign(N, 1);
    NSucc.assign(N, 0);
    for (int K = int(N) - 1; K >= 0; --K) {          // SUnits are numbered in program order; edges go forward
      SUnit &SU = DAG->SUnits[K];
      for (const SDep &E : SU.Succs) {
        SUnit *S = E.getSUnit();
        if (E.isWeak())
          continue;
        if (S == &DAG->ExitSU) {
          // the region ends at the block's branch (outside the region): a value the branch reads must be ready one
          // bundle before it, so the branch -- which closes the last bundle -- adds one bundle of height (M2: the
          // loop counter scheduled into the last bundle pushed the branch into a bundle of its own)
          const MachineInstr *X = S->getInstr();
          if (X && APARABundleRules::isCtrl(*X) && E.getKind() == SDep::Data)
            Height[K] = std::max(Height[K], 2u);
          continue;
        }
        if (S->isBoundaryNode())
          continue;
        Height[K] = std::max(Height[K], Height[S->NodeNum] + dist(SU, E));
        ++NSucc[K];
      }
    }
    // multi-priority list scheduling: keep the priority whose dry run opens the fewest bundles (ties: Mode 0)
    Mode = APARAPostSchedTie ? 0 : 1;
    if (APARASchedMulti && N > 2) {
      unsigned BestB = simulate(Mode);
      for (unsigned Md = 0; Md < 5; ++Md)
        if (Md != Mode) {
          unsigned B = simulate(Md);
          if (B < BestB)
            BestB = B, Mode = Md;
        }
    }
  }
  bool doMBBSchedRegionsTopDown() const override { return true; }
  void releaseTopNode(SUnit *SU) override { Ready.push_back(SU); }
  void releaseBottomNode(SUnit *) override {}
  void schedNode(SUnit *SU, bool) override {
    const MachineInstr &MI = *SU->getInstr();
    Open.push_back(&MI);
    RemDiv -= APARABundleRules::isDiv(MI);
    RemMem -= APARABundleRules::isMem(MI);
    --RemAll;
  }
  SUnit *pickNode(bool &IsTopNode) override {
    IsTopNode = true;
    if (Ready.empty())
      return nullptr;
    updateCritical();
    SUnit *Best = nullptr;
    for (SUnit *SU : Ready)
      if (Rules->fits(Open, *SU->getInstr()) && (!Best || better(SU, Best)))
        Best = SU;
    if (!Best) {                                      // nothing fits: close the bundle
      Open.clear();
      for (SUnit *SU : Ready)
        if (!Best || better(SU, Best))
          Best = SU;
    }
    Ready.erase(llvm::find(Ready, Best));
    return Best;
  }
};
} // namespace

ScheduleDAGInstrs *llvm::createAPARAPostScheduler(MachineSchedContext *C) {
  return new ScheduleDAGMI(C, std::make_unique<APARABundleStrategy>(C), /*RemoveKillFlags=*/true);
}
