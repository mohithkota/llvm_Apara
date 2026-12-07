//===-- APARA.td - APARA target (8-issue VLIW, isa.txt) ----*- tablegen -*-===//
// llvm_frontend_complier T1 (2026-11-17). Describes the FIXED APARA ISA
// (engine_isp/isa/isa.txt); output is sequential .mcode for the APARA assembler,
// packed into bundles by the existing bundler.
//===----------------------------------------------------------------------===//
include "llvm/Target/Target.td"
include "APARARegisterInfo.td"
include "APARACallingConv.td"
include "APARAInstrInfo.td"

def APARAInstrInfo : InstrInfo;
// 8 instructions per bundle, every result usable one bundle later (isa.txt l.97-142); the existing bundler packs.
def APARAItineraries : ProcessorItineraries<
    [SLOT0, SLOT1, SLOT2, SLOT3, SLOT4, SLOT5, SLOT6, SLOT7, MEM0, MEM1, MEM2, MEM3, CTI0, DIV0], [], [
  InstrItinData<IIC_ALU, [InstrStage<1, [SLOT0, SLOT1, SLOT2, SLOT3, SLOT4, SLOT5, SLOT6, SLOT7]>]>,
  InstrItinData<IIC_MEM, [InstrStage<1, [MEM0, MEM1, MEM2, MEM3]>]>,
  InstrItinData<IIC_CTI, [InstrStage<1, [CTI0]>]>,
  InstrItinData<IIC_DIV, [InstrStage<1, [DIV0]>]>]>;
def APARAModel : SchedMachineModel {
  let Itineraries = APARAItineraries;                // bundle resources for LLVM's VLIW scheduler (DFA)
  let IssueWidth = 8;
  let MicroOpBufferSize = 0;          // in order
  let LoadLatency = 1;
  // Q5: EarlyIfConversion weighs a branch by MispredictPenalty (in cycles, half of it as the depth limit for the
  // condition). APARA does not speculate: a branch waits for its condition like a $cmov does, and it ends its bundle
  // (8 issue slots). 8 = one bundle of issue slots.
  let MispredictPenalty = 8;
  let CompleteModel = 0;
}
def : ProcessorModel<"generic", APARAModel, []>;

// Cost-input fix (2026-11-23, LLVM_COST_AUDIT_20261123.md): a second processor model, selected with -mcpu=apara-sm,
// that adds per-instruction processor resources to the same itineraries (ItinRW). With it hasInstrSchedModel() is
// true, so MachineTraceMetrics (EarlyIfConversion, MachineCombiner), the machine scheduler and MachinePipeliner see
// APARA's real limits: 8 issue slots per bundle; a load / store takes an issue slot AND one of 4 memory lanes; a
// branch takes a slot and the branch unit; a divide a slot and the single divider; every result is ready after one
// bundle. The default model ("generic") is unchanged; the packetizer's DFA still comes from the itineraries.
def APARASlot : ProcResource<8>;
def APARAMemLane : ProcResource<4>;
def APARACti : ProcResource<1>;
def APARADiv : ProcResource<1>;
def APARAWriteALU : SchedWrite;
def APARAWriteMEM : SchedWrite;
def APARAWriteCTI : SchedWrite;
def APARAWriteDIV : SchedWrite;
def APARAModelSM : SchedMachineModel {
  let Itineraries = APARAItineraries;
  let IssueWidth = 8;
  let MicroOpBufferSize = 0;
  let LoadLatency = 1;
  let MispredictPenalty = 8;
  let CompleteModel = 0;
}
let SchedModel = APARAModelSM in {
  def : WriteRes<APARAWriteALU, [APARASlot]> { let Latency = 1; }
  def : WriteRes<APARAWriteMEM, [APARASlot, APARAMemLane]> { let Latency = 1; }
  def : WriteRes<APARAWriteCTI, [APARASlot, APARACti]> { let Latency = 1; }
  def : WriteRes<APARAWriteDIV, [APARASlot, APARADiv]> { let Latency = 1; }
  def : ItinRW<[APARAWriteALU], [IIC_ALU]>;
  def : ItinRW<[APARAWriteMEM], [IIC_MEM]>;
  def : ItinRW<[APARAWriteCTI], [IIC_CTI]>;
  def : ItinRW<[APARAWriteDIV], [IIC_DIV]>;
}
def : ProcessorModel<"apara-sm", APARAModelSM, []>;
def APARA : Target { let InstructionSet = APARAInstrInfo; }
