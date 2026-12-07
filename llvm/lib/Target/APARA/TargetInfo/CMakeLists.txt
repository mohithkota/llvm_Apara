add_llvm_component_library(LLVMAPARAInfo
  APARATargetInfo.cpp

  LINK_COMPONENTS
  MC
  Support

  ADD_TO_COMPONENT
  APARA
  )
