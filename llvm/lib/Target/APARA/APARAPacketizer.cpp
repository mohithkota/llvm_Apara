//===-- APARAPacketizer.cpp - APARA bundle packer (B1) ---------------------===//
// llvm_frontend_complier B1 (2026-11-18). LLVM's VLIWPacketizerList (as Hexagon) with the bundle-legality rules of the
// production packer, compiler/bundler.py `_pack_bundles` (each rule measured or confirmed on the simulator /
// hardware; the comment names the bundler split reason):
//   Control   nothing follows a control transfer ($call / branch / $return) in its bundle
//   RAW       an instruction reading a register an earlier one in the bundle writes
//   WAW       two writes of one register; a $cmov also writes its test register back (bundler _cmov_check)
//   MemAlias  an access that may touch the bytes of an earlier STORE in the bundle (a load in the same bundle
//             reads the pre-store value; load -> store of one address is legal, reads happen first)
//   MemPhase  a non-memory instruction writing a register an earlier $ld / $st reads (the aligner places $ld/$st
//             in later slots, so they would see the new value)
//   Call      a $call in a bundle that writes SP ($r27)
//   MemLane   at most 4 loads / stores;  FUnit: at most 1 divide;  BundleFull: at most 8 instructions
// WAR (an earlier instruction reads what a later one writes) is legal: every operand is read before any result is
// written. Labels (basic-block starts) open a bundle: packets never cross a block. Memory disambiguation is LLVM's
// alias analysis on the memory operands (MachineInstr::mayAlias), in place of bundler.py's textual + ;ob rule.
// Opt-in: -apara-packetize (llc). The AsmPrinter prints a BUNDLE as one `||` bundle.
//===----------------------------------------------------------------------===//
#include "APARA.h"
#include "APARAInstrInfo.h"
#include "APARASubtarget.h"
#include "APARABundleRules.h"
#include "llvm/Analysis/AliasAnalysis.h"
#include "llvm/CodeGen/DFAPacketizer.h"
#include "llvm/CodeGen/MachineFunctionPass.h"
#include "llvm/CodeGen/MachineLoopInfo.h"
#include "llvm/CodeGen/ScheduleDAG.h"
#include "llvm/CodeGen/TargetRegisterInfo.h"
#include "llvm/Support/CommandLine.h"

using namespace llvm;

#define DEBUG_TYPE "apara-packetizer"

cl::opt<bool> llvm::APARAPacketize("apara-packetize", cl::init(false),
                                   cl::desc("APARA: pack bundles in LLVM (B1) instead of compiler/bundler.py"));

namespace {
class APARAPacketizerList : public VLIWPacketizerList {
  APARABundleRules Rules;

public:
  APARAPacketizerList(MachineFunction &MF, MachineLoopInfo &MLI, AAResults *AA)
      : VLIWPacketizerList(MF, MLI, AA), Rules(MF.getSubtarget().getRegisterInfo(), AA) {}

  bool ignorePseudoInstruction(const MachineInstr &MI, const MachineBasicBlock *) override {
    return MI.isDebugInstr() || MI.isKill() || MI.isImplicitDef() || MI.isCFIInstruction() || MI.isLabel();
  }
  // LADDR is a pseudo only for selection: it prints as one `$set` and packs like any ALU instruction
  bool isSoloInstruction(const MachineInstr &MI) override {
    return MI.isInlineAsm() || (MI.isPseudo() && MI.getOpcode() != APARA::LADDR);
  }
  bool shouldAddToPacket(const MachineInstr &MI) override {
    SmallVector<const MachineInstr *, 8> Open(CurrentPacketMIs.begin(), CurrentPacketMIs.end());
    return Rules.lanes(Open, MI);
  }
  // SUI: the instruction being added (later in program order); SUJ: one already in the packet (earlier)
  bool isLegalToPacketizeTogether(SUnit *SUI, SUnit *SUJ) override {
    return Rules.legal(*SUI->getInstr(), *SUJ->getInstr());
  }
  bool isLegalToPruneDependencies(SUnit *, SUnit *) override { return false; }
};

class APARAPacketizer : public MachineFunctionPass {
public:
  static char ID;
  APARAPacketizer() : MachineFunctionPass(ID) {}
  StringRef getPassName() const override { return "APARA bundle packer (B1)"; }
  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.setPreservesCFG();
    AU.addRequired<AAResultsWrapperPass>();
    AU.addRequired<MachineLoopInfo>();
    AU.addPreserved<MachineLoopInfo>();
    MachineFunctionPass::getAnalysisUsage(AU);
  }
  MachineFunctionProperties getRequiredProperties() const override {
    return MachineFunctionProperties().set(MachineFunctionProperties::Property::NoVRegs);
  }
  bool runOnMachineFunction(MachineFunction &MF) override {
    if (!APARAPacketize || skipFunction(MF.getFunction()))
      return false;
    auto &MLI = getAnalysis<MachineLoopInfo>();
    AAResults *AA = &getAnalysis<AAResultsWrapperPass>().getAAResults();
    APARAPacketizerList P(MF, MLI, AA);
    for (MachineBasicBlock &MBB : MF) {
      // the whole block is one region: a branch / call may close a bundle of independent work (bundler.py)
      MachineBasicBlock::iterator B = MBB.begin(), E = MBB.end();
      if (B != E)
        P.PacketizeMIs(&MBB, B, E);
    }
    return true;
  }
};
char APARAPacketizer::ID = 0;
} // namespace

FunctionPass *llvm::createAPARAPacketizer() { return new APARAPacketizer(); }
