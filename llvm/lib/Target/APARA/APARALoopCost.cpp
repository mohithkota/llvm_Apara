//===-- APARALoopCost.cpp - APARA loop cost model (analysis only) ----------===//
// LOOP_ARRAY_MECHANISM.md step 1 (2026-11-22): the shared APARA execution-model estimate that every loop / array
// transformation is meant to consult (policy step 3). ANALYSIS ONLY: it changes nothing; with -apara-loop-cost-report
// it prints one line per innermost loop.
//   Pre-RA run (estimate), per innermost loop, per iteration:
//     N   real instructions (no PHI / COPY / IMPLICIT_DEF / debug), M memory operations, D divides
//     Rec longest loop-carried chain: from a header PHI along RAW edges (unit latency) to the value that feeds the
//         PHI back from the latch, + 1 (the carried edge)
//     estimate = max(ceil(N / 8), ceil(M / 4), D, Rec) bundles
//     pressure = carried PHIs + loop-invariant virtual registers used in the loop + peak of block-local live values
//                (linear scan per block); > 28 -> the loop is predicted to spill
//   Pre-emit run (mapping only): prints the final label (function_bb<number>) of each innermost loop header with the
//   header's IR block name, so the estimate can be checked against measured bundles per iteration.
// The model is the one used by the measurement tools (llvm_mii.py: ResMII / RecMII) moved into the compiler.
#include "APARAFacts.h"
#include "APARA.h"
#include "APARABundleRules.h"
#include "llvm/Analysis/AliasAnalysis.h"
#include "llvm/CodeGen/MachineBlockFrequencyInfo.h"
#include "llvm/CodeGen/MachineFunctionPass.h"
#include "llvm/CodeGen/MachineLoopInfo.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/Format.h"
#include "llvm/Support/raw_ostream.h"

using namespace llvm;

static cl::opt<bool> LoopCostReport("apara-loop-cost-report", cl::init(false),
    cl::desc("APARA: print the loop cost model's estimate per innermost loop (analysis only)"));
// hub premise test (2026-12-05): the compiler's own tick estimate of a function after bundling, E = sum over blocks of
// (final bundles in the block) x (block frequency relative to the entry, MachineBlockFrequencyInfo). Analysis only.
static cl::opt<bool> EstReport("apara-est-report", cl::init(false),
    cl::desc("APARA: print E = sum bundles x relative block frequency per function after bundling (analysis only)"));

namespace {
static bool isReal(const MachineInstr &MI) {
  return !MI.isPHI() && !MI.isCopy() && !MI.isImplicitDef() && !MI.isDebugInstr() && !MI.isKill() &&
         !MI.isCFIInstruction() && !MI.isLabel();
}

struct APARALoopCost : public MachineFunctionPass {
  static char ID;
  bool PreEmit;
  explicit APARALoopCost(bool PE = false) : MachineFunctionPass(ID), PreEmit(PE) {}
  StringRef getPassName() const override { return "APARA loop cost model (analysis)"; }
  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.addRequired<MachineLoopInfo>();
    AU.addRequired<MachineBlockFrequencyInfo>();
    AU.addRequired<AAResultsWrapperPass>();
    AU.setPreservesAll();
    MachineFunctionPass::getAnalysisUsage(AU);
  }
  static std::string irName(const MachineBasicBlock *B) {
    const BasicBlock *BB = B->getBasicBlock();
    return BB && BB->hasName() ? BB->getName().str() : std::string("?");
  }

  // one block without overlap: max(instructions / 8, memory ops / 4, divides, critical path); the critical path counts
  // RAW edges (unit latency), memory order (MachineInstr::mayAlias on the memory operands: a load / store after a store,
  // a store after a load) and the edge from the last value to the terminator (the branch reads it one bundle later)
  AAResults *AA = nullptr;
  unsigned blockBundles(const MachineBasicBlock &B) {
    unsigned N = 0, M = 0, D = 0, CP = 0;
    DenseMap<Register, unsigned> T;
    SmallVector<std::pair<const MachineInstr *, unsigned>, 16> Mem;
    for (const MachineInstr &MI : B) {
      if (!isReal(MI) && !MI.isTerminator())
        continue;
      unsigned t = 1;
      for (const MachineOperand &MO : MI.operands())
        if (MO.isReg() && MO.isUse() && MO.getReg().isVirtual()) {
          auto It = T.find(MO.getReg());
          if (It != T.end())
            t = std::max(t, It->second + 1);
        }
      if (MI.mayLoad() || MI.mayStore()) {
        for (auto &P : Mem)
          if ((P.first->mayStore() || MI.mayStore()) && P.first->mayAlias(AA, MI, true))
            t = std::max(t, P.second + ((MI.mayStore() && !P.first->mayStore()) ? 0u : 1u));
        Mem.push_back({&MI, t});
      }
      for (const MachineOperand &MO : MI.operands())
        if (MO.isReg() && MO.isDef() && MO.getReg().isVirtual())
          T[MO.getReg()] = t;
      CP = std::max(CP, t);
      if (isReal(MI) && !MI.isTerminator()) {
        ++N;
        if (MI.mayLoad() || MI.mayStore())
          ++M;
        if (APARABundleRules::isDiv(MI))
          ++D;
      }
    }
    return std::max({(N + 7) / 8, (M + 3) / 4, D, CP, 1u});
  }

  void estimate(MachineFunction &MF, MachineLoop *L) {
    MachineRegisterInfo &MRI = MF.getRegInfo();
    unsigned N = 0, M = 0, D = 0;
    SmallPtrSet<const MachineBasicBlock *, 8> InLoop(L->block_begin(), L->block_end());
    DenseSet<Register> DefInLoop, Inv;
    for (MachineBasicBlock *B : L->blocks())
      for (MachineInstr &MI : *B) {
        for (const MachineOperand &MO : MI.operands())
          if (MO.isReg() && MO.isDef() && MO.getReg().isVirtual())
            DefInLoop.insert(MO.getReg());
        if (!isReal(MI))
          continue;
        ++N;
        if (MI.mayLoad() || MI.mayStore())
          ++M;
        if (APARABundleRules::isDiv(MI))
          ++D;
      }
    for (MachineBasicBlock *B : L->blocks())
      for (MachineInstr &MI : *B)
        for (const MachineOperand &MO : MI.operands())
          if (MO.isReg() && MO.isUse() && MO.getReg().isVirtual() && !DefInLoop.count(MO.getReg()))
            Inv.insert(MO.getReg());
    // carried chain: from each header PHI through RAW uses inside the loop (topological by block order, unit latency)
    unsigned Rec = 1, Carried = 0;
    MachineBasicBlock *H = L->getHeader();
    for (MachineInstr &Phi : H->phis()) {
      ++Carried;
      Register P = Phi.getOperand(0).getReg();
      Register Back;
      for (unsigned i = 1; i + 1 < Phi.getNumOperands(); i += 2)
        if (InLoop.count(Phi.getOperand(i + 1).getMBB()))
          Back = Phi.getOperand(i).getReg();
      if (!Back.isValid())
        continue;
      DenseMap<Register, unsigned> Depth;
      Depth[P] = 0;
      bool Changed = true;
      for (unsigned Iter = 0; Changed && Iter < 4; ++Iter) {   // a few passes cover forward block order + copies
        Changed = false;
        for (MachineBasicBlock *B : L->blocks())
          for (MachineInstr &MI : *B) {
            if (MI.isPHI())
              continue;
            unsigned In = 0;
            bool Any = false;
            for (const MachineOperand &MO : MI.operands())
              if (MO.isReg() && MO.isUse() && MO.getReg().isVirtual()) {
                auto It = Depth.find(MO.getReg());
                if (It != Depth.end()) {
                  In = std::max(In, It->second);
                  Any = true;
                }
              }
            if (!Any)
              continue;
            unsigned Out = In + (isReal(MI) ? 1 : 0);
            for (const MachineOperand &MO : MI.operands())
              if (MO.isReg() && MO.isDef() && MO.getReg().isVirtual()) {
                auto &Dv = Depth[MO.getReg()];
                if (Out > Dv) {
                  Dv = Out;
                  Changed = true;
                }
              }
          }
      }
      auto It = Depth.find(Back);
      if (It != Depth.end())
        Rec = std::max(Rec, It->second + 1);
    }
    // block-local peak: values defined and still to be read inside the block
    unsigned Peak = 0;
    for (MachineBasicBlock *B : L->blocks()) {
      DenseMap<Register, unsigned> LastUse;
      unsigned Idx = 0;
      for (MachineInstr &MI : *B) {
        for (const MachineOperand &MO : MI.operands())
          if (MO.isReg() && MO.isUse() && MO.getReg().isVirtual())
            LastUse[MO.getReg()] = Idx;
        ++Idx;
      }
      DenseSet<Register> Live;
      Idx = 0;
      for (MachineInstr &MI : *B) {
        for (const MachineOperand &MO : MI.operands())
          if (MO.isReg() && MO.isUse() && MO.getReg().isVirtual()) {
            auto It = LastUse.find(MO.getReg());
            if (It != LastUse.end() && It->second == Idx)
              Live.erase(MO.getReg());
          }
        for (const MachineOperand &MO : MI.operands())
          if (MO.isReg() && MO.isDef() && MO.getReg().isVirtual() && LastUse.count(MO.getReg()))
            Live.insert(MO.getReg());
        Peak = std::max<unsigned>(Peak, Live.size());
        ++Idx;
      }
    }
    // no overlap of iterations today: one iteration = the blocks it runs, each at its own schedule length, weighted by
    // the block frequency relative to the header (MachineBlockFrequencyInfo)
    MachineBlockFrequencyInfo &MBFI = getAnalysis<MachineBlockFrequencyInfo>();
    double HF = std::max<double>(1.0, MBFI.getBlockFreq(H).getFrequency());
    double Sum = 0;
    for (MachineBasicBlock *B : L->blocks())
      Sum += blockBundles(*B) * (MBFI.getBlockFreq(B).getFrequency() / HF);
    unsigned ResRec = std::max({APARAFacts::ceilDiv(N, APARAFacts::IssueWidth), APARAFacts::ceilDiv(M, APARAFacts::MemLanes), D, Rec, 1u});   // what an overlapped (pipelined) loop needs
    unsigned Est = std::max<unsigned>(1, (unsigned)(Sum + 0.5));
    unsigned Pressure = Carried + Inv.size() + Peak;
    errs() << "apara-loop-cost " << MF.getName() << " header=" << irName(H) << " blocks=" << L->getNumBlocks()
           << " N=" << N << " M=" << M << " D=" << D << " Rec=" << Rec << " mii=" << ResRec << " est=" << Est << " pressure=" << Pressure
           << (Pressure > APARAFacts::PoolRegs ? " SPILL" : "") << "\n";
    (void)MRI;
  }

  bool runOnMachineFunction(MachineFunction &MF) override {
    if (PreEmit && EstReport) {
      auto &MBFI = getAnalysis<MachineBlockFrequencyInfo>();
      double E = 0;
      unsigned Static = 0;
      for (MachineBasicBlock &MBB : MF) {
        unsigned B = 0;
        for (MachineInstr &MI : MBB)                     // top-level iteration: one BUNDLE (or lone instr) = one bundle
          if (!MI.isDebugInstr() && !MI.isCFIInstruction() && !MI.isLabel() && !MI.isImplicitDef() && !MI.isKill())
            ++B;
        Static += B;
        E += B * MBFI.getBlockFreqRelativeToEntryBlock(&MBB);
      }
      errs() << "apara-est " << MF.getName() << " E=" << format("%.1f", E) << " static=" << Static << "\n";
    }
    if (!LoopCostReport)
      return false;
    MachineLoopInfo &MLI = getAnalysis<MachineLoopInfo>();
    AA = &getAnalysis<AAResultsWrapperPass>().getAAResults();
    SmallVector<MachineLoop *, 16> Work(MLI.begin(), MLI.end());
    while (!Work.empty()) {
      MachineLoop *L = Work.pop_back_val();
      if (!L->getSubLoops().empty()) {
        Work.append(L->begin(), L->end());
        continue;
      }
      if (PreEmit) {
        errs() << "apara-loop-label " << MF.getName() << " header=" << irName(L->getHeader()) << " label="
               << MF.getName() << "_bb" << L->getHeader()->getNumber();
        // 2026-12-06 (planner v2): every block label of the loop, so measured ticks (simulator trace) can be summed
        // per loop and joined with this loop's estimate. Analysis output only.
        errs() << " labels=";
        bool First = true;
        for (MachineBasicBlock *B : L->blocks()) {
          errs() << (First ? "" : ",") << MF.getName() << "_bb" << B->getNumber();
          First = false;
        }
        errs() << "\n";
      } else
        estimate(MF, L);
    }
    return false;
  }
};
} // namespace
char APARALoopCost::ID = 0;
FunctionPass *llvm::createAPARALoopCost(bool PreEmit) { return new APARALoopCost(PreEmit); }
