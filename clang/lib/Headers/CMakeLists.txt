# core_files list contains the headers shared by all platforms.
# Please consider adding new platform specific headers
# to platform specific lists below.
set(core_files
  apara.h
  apara_c.h
  apara/limits.h
  apara/stddef.h
  apara/stdint.h
  builtins.h
  float.h
  inttypes.h
  iso646.h
  limits.h
  module.modulemap
  stdalign.h
  stdarg.h
  __stdarg___gnuc_va_list.h
  __stdarg___va_copy.h
  __stdarg_va_arg.h
  __stdarg_va_copy.h
  __stdarg_va_list.h
  stdatomic.h
  stdbool.h
  stdckdint.h
  stddef.h
  __stddef_max_align_t.h
  __stddef_null.h
  __stddef_nullptr_t.h
  __stddef_offsetof.h
  __stddef_ptrdiff_t.h
  __stddef_rsize_t.h
  __stddef_size_t.h
  __stddef_unreachable.h
  __stddef_wchar_t.h
  __stddef_wint_t.h
  stdint.h
  stdnoreturn.h
  tgmath.h
  unwind.h
  varargs.h
  )

set(arm_common_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(arm_only_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(aarch64_only_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(cuda_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(hexagon_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(hip_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(hlsl_h)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed
set(hlsl_subdir_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed
set(hlsl_files
  ${hlsl_h}
  ${hlsl_subdir_files}
  )

set(loongarch_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(mips_msa_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(opencl_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(ppc_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(ppc_htm_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(riscv_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(systemz_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(ve_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(webassembly_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(x86_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(windows_only_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(utility_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(files
  ${core_files}
  ${arm_common_files}
  ${arm_only_files}
  ${aarch64_only_files}
  ${cuda_files}
  ${hexagon_files}
  ${hip_files}
  ${loongarch_files}
  ${mips_msa_files}
  ${opencl_files}
  ${ppc_files}
  ${ppc_htm_files}
  ${riscv_files}
  ${systemz_files}
  ${ve_files}
  ${x86_files}
  ${webassembly_files}
  ${windows_only_files}
  ${utility_files}
  )

set(cuda_wrapper_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(cuda_wrapper_bits_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(ppc_wrapper_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(openmp_wrapper_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

set(llvm_libc_wrapper_files)  # APARA wash (2026-12-07): other-CPU / GPU / OS headers removed

include(GetClangResourceDir)
get_clang_resource_dir(output_dir PREFIX ${LLVM_LIBRARY_OUTPUT_INTDIR}/.. SUBDIR include)
set(out_files)
set(generated_files)

set(arm_common_generated_files)
set(arm_only_generated_files)
set(aarch64_only_generated_files)
set(riscv_generated_files)

function(copy_header_to_output_dir src_dir file)
  set(src ${src_dir}/${file})
  set(dst ${output_dir}/${file})
  add_custom_command(OUTPUT ${dst}
    DEPENDS ${src}
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${src} ${dst}
    COMMENT "Copying clang's ${file}...")
  list(APPEND out_files ${dst})
  set(out_files ${out_files} PARENT_SCOPE)
endfunction(copy_header_to_output_dir)

function(clang_generate_header td_option td_file out_file)
  clang_tablegen(${out_file} ${td_option}
  -I ${CLANG_SOURCE_DIR}/include/clang/Basic/
  SOURCE ${CLANG_SOURCE_DIR}/include/clang/Basic/${td_file})

  copy_header_to_output_dir(${CMAKE_CURRENT_BINARY_DIR} ${out_file})
  set(out_files ${out_files} PARENT_SCOPE)
  list(APPEND generated_files "${CMAKE_CURRENT_BINARY_DIR}/${out_file}")
  set(generated_files ${generated_files} PARENT_SCOPE)
endfunction(clang_generate_header)


# Copy header files from the source directory to the build directory
foreach( f ${files} ${cuda_wrapper_files} ${cuda_wrapper_bits_files}
           ${ppc_wrapper_files} ${openmp_wrapper_files} ${hlsl_files}
           ${llvm_libc_wrapper_files})
  copy_header_to_output_dir(${CMAKE_CURRENT_SOURCE_DIR} ${f})
endforeach( f )

# Generate header files and copy them to the build directory


# Check if the generated headers are included in a target specific lists
# Currently, all generated headers are target specific.
set(all_target_specific_generated_files
  ${arm_common_generated_files}
  ${arm_only_generated_files}
  ${aarch64_only_generated_files}
  ${riscv_generated_files})
foreach( f ${generated_files} )
  if (NOT ${f} IN_LIST all_target_specific_generated_files)
    message(WARNING "${f} is a generated header but it is not included in any "
                    "target specific header lists! The resource-headers "
                    "distribtion target will be incorrect!")
  endif()
endforeach( f )

function(add_header_target target_name file_list)
  add_custom_target(${target_name} DEPENDS ${file_list})
  set_target_properties(${target_name} PROPERTIES
    FOLDER "Misc"
    RUNTIME_OUTPUT_DIRECTORY "${output_dir}")
endfunction()

# The catch-all clang-resource-headers target
add_custom_target("clang-resource-headers" ALL DEPENDS ${out_files})
set_target_properties("clang-resource-headers" PROPERTIES
  FOLDER "Misc"
  RUNTIME_OUTPUT_DIRECTORY "${output_dir}")
add_dependencies("clang-resource-headers"
                 "core-resource-headers")

# Core/common headers
add_header_target("core-resource-headers" ${core_files})

# Architecture/platform specific targets

# Other header groupings

get_clang_resource_dir(header_install_dir SUBDIR include)

#############################################################
# Install rules for the catch-all clang-resource-headers target
install(
  FILES ${files} ${generated_files}
  DESTINATION ${header_install_dir}
  COMPONENT clang-resource-headers)






#############################################################
# Install rules for separate header lists
install(
  FILES ${core_files}
  DESTINATION ${header_install_dir}
  EXCLUDE_FROM_ALL
  COMPONENT core-resource-headers)




















if(NOT CLANG_ENABLE_HLSL)
  set(EXCLUDE_HLSL EXCLUDE_FROM_ALL)
endif()







#############################################################

if (NOT LLVM_ENABLE_IDE)
  add_llvm_install_targets(install-clang-resource-headers
                           DEPENDS clang-resource-headers
                           COMPONENT clang-resource-headers)

  add_llvm_install_targets(install-core-resource-headers
                           DEPENDS core-resource-headers
                           COMPONENT core-resource-headers)

endif()

source_group("Clang Runtime Headers" FILES ${files})
