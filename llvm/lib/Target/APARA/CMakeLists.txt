add_llvm_component_group(APARA)

set(LLVM_TARGET_DEFINITIONS APARA.td)

tablegen(LLVM APARAGenCallingConv.inc -gen-callingconv)
tablegen(LLVM APARAGenDAGISel.inc -gen-dag-isel)
tablegen(LLVM APARAGenDFAPacketizer.inc -gen-dfa-packetizer)
tablegen(LLVM APARAGenInstrInfo.inc -gen-instr-info)
tablegen(LLVM APARAGenRegisterInfo.inc -gen-register-info)
tablegen(LLVM APARAGenSubtargetInfo.inc -gen-subtarget)
tablegen(LLVM APARAGenSearchableTables.inc -gen-searchable-tables)

add_public_tablegen_target(APARACommonTableGen)

add_llvm_target(APARACodeGen
  APARAAlignGlobals.cpp
  APARACountdownLoops.cpp
  APARAWidenNSW.cpp
  APARAAliasVersion.cpp
  APARAOptTypedTest.cpp
  APARALoopCost.cpp
  APARARebase.cpp
  APARANonNegCmp.cpp
  APARAWordGather.cpp
  APARADecide.cpp
  APARAStoreIfCvt.cpp
  APARAUnrollPlan.cpp
  APARABorderVersion.cpp
  APARAAccumPlan.cpp
  APARAWholeProgram.cpp
  APARANarrowMul.cpp
  APARASafeLoadIfCvt.cpp
  APARAPadCopy.cpp
  APARALoopReverse.cpp
  APARAJamPlan.cpp
  APARADecBranch.cpp
  APARAAsmPrinter.cpp
  APARAFrameLowering.cpp
  APARAImage.cpp
  APARAInstrInfo.cpp
  APARAISelDAGToDAG.cpp
  APARAISelLowering.cpp
  APARALoadStoreMerge.cpp
  APARABundleRules.cpp
  APARAPacketizer.cpp
  APARAPostSched.cpp
  APARARename.cpp
  APARAIncHoist.cpp
  APARARegisterInfo.cpp
  APARASubtarget.cpp
  APARATargetMachine.cpp
  APARAVaStart.cpp

  LINK_COMPONENTS
  Analysis
  AsmPrinter
  CodeGen
  CodeGenTypes
  Core
  APARADesc
  APARAInfo
  MC
  Passes
  SelectionDAG
  Support
  Target
  TargetParser

  ADD_TO_COMPONENT
  APARA
  )

add_subdirectory(MCTargetDesc)
add_subdirectory(TargetInfo)
