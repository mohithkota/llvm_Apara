set(LLVM_LINK_COMPONENTS Support)
add_clang_tool(apara-c-convert AparaCConvert.cpp)
clang_target_link_libraries(apara-c-convert PRIVATE clangAST clangBasic clangFrontend clangRewrite clangTooling)
