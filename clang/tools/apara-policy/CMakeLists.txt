# APARA C subset check (FE3): production's policy_ast rules as a clang plugin, loaded by the APARA toolchain.
add_llvm_library(APARAPolicy MODULE APARAPolicy.cpp PLUGIN_TOOL clang)

# One source of truth: the plugin's tables (APARAPolicyTables.inc) and APARA's stdint.h / stddef.h / limits.h
# (clang/lib/Headers/apara/) are GENERATED from the APARA compiler's Python tables by gen_apara_tables.py on every
# build where one of them changed. Without APARA_TABLES_ROOT the committed generated files are used as they are.
set(APARA_TABLES_ROOT "$ENV{HOME}/llvm_frontend_complier" CACHE PATH
    "APARA compiler tree (compiler/apara_types.py, c_policy.py, c_contract.py, hybrid/policy_ast.py)")
if(EXISTS "${APARA_TABLES_ROOT}/compiler/apara_types.py")
  find_package(Python3 REQUIRED COMPONENTS Interpreter)
  set(_apara_py
    ${APARA_TABLES_ROOT}/compiler/apara_types.py ${APARA_TABLES_ROOT}/compiler/c_policy.py
    ${APARA_TABLES_ROOT}/compiler/c_contract.py ${APARA_TABLES_ROOT}/hybrid/policy_ast.py)
  set(_apara_stamp ${CMAKE_CURRENT_BINARY_DIR}/apara-tables.stamp)
  add_custom_command(OUTPUT ${_apara_stamp}
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/gen_apara_tables.py
            --tables-root ${APARA_TABLES_ROOT} --stamp ${_apara_stamp} ${CLANG_SOURCE_DIR}/..
    DEPENDS ${_apara_py} ${CMAKE_CURRENT_SOURCE_DIR}/gen_apara_tables.py
    COMMENT "APARA: tables + standard headers from the compiler's Python tables")
  add_custom_target(apara-tables DEPENDS ${_apara_stamp})
  add_dependencies(APARAPolicy apara-tables)
  if(TARGET clang-resource-headers)
    add_dependencies(clang-resource-headers apara-tables)
  endif()
  message(STATUS "APARA tables generated from ${APARA_TABLES_ROOT}")
else()
  message(WARNING "APARA_TABLES_ROOT=${APARA_TABLES_ROOT} has no compiler/apara_types.py: using the committed generated tables")
endif()
