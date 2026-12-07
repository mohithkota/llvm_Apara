add_llvm_component_library(LLVMAPARADesc
  APARAMCTargetDesc.cpp

  LINK_COMPONENTS
  APARAInfo
  MC
  Support
  TargetParser

  ADD_TO_COMPONENT
  APARA
  )
