# Blind Sonnet check #3 (final, 2026-12-07 ~19:40) -- summary
VERDICT (reviewer): nothing from x86, ARM, RISC-V, PowerPC, GPU, COFF, Mach-O, MS ABI, OpenMP, CUDA, OpenCL or HLSL code
does real work in `clang --target=apara -O2 -c` or llc. Triple / TargetInfo / ABI / builtins / intrinsics are APARA-only.
Reachable leftovers it found:
- VALUES from other platforms' defaults (owner decision, value-replacement phase) -> see VALUES_FOR_OWNER.md
- inert option registrations: vec-extabi (AIX), no-type-check (Wasm), MachO atexit dtor lowering -> REMOVED after the check;
  lto-aix-system-assembler (LTO only, not on the -c path) left.
- inert unconditional bodies: TLI setUnavailable for Darwin/MSVC/AIX/NVVM names, CGBuiltin PPC __ieee128 / AIX tables built
  but unread, float-macro table literals for x87/PPC (APARA picks the double ones), no-op OpenMP/OpenACC pragma handlers.
- option-gated (off by default): -fms-extensions / -fms-compatibility (only via -Xclang), --driver-mode=cl|flang|dxc,
  -vector-library, -fwasm-exceptions / -fseh-exceptions.
Largest dead blocks (cannot run): OMPIRBuilder 7.2k, MS demangler 3.1k, OpenMP AST nodes 5.3k, MS VFTable 1.4k,
MS record layout 0.9k, OpenMPKinds 0.9k, MSVCPaths 0.7k, Flang driver 0.6k, OffloadWrapper 0.6k, AArch64/x86/SystemZ/Hexagon va_list builders 0.35k.
