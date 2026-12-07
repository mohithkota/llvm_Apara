# Blind Sonnet check #1 (2026-12-07 ~12:30) -- summary
Reviewer got only the tree, the compiled-source list and the question.

Confirmed gone: every foreign backend, per-CPU builtin, target-info and ABI-info; llvm/lib/Target = APARA only;
Triple ArchType = APARA, ObjectFormatType = ELF; Mach-O/COFF/Wasm/XCOFF writers and readers; Win/ARM/Wasm EH printers.

Remaining (about 150 groups). Reachable on an apara C compile (all inert or evaluated-false):
1. TargetLoweringBase + RuntimeLibcalls.def: F80 / PPCF128 libcall names, Darwin / OpenBSD / Windows libcall rules.
2. clang TargetInfo defaults: Ibm128Format=PPCDoubleDouble, SVE/RVV/AMDGPU/ARM-CDE flags, MSVC-vs-Itanium ABI choice.
3. TargetLibraryInfo: Darwin / macOS / iOS / Windows / MSVCRT / FreeBSD / Solaris / Emscripten libfunc rules.
4. BinaryFormat/Magic + Object (TapiUniversal): COFF / PE / XCOFF / Mach-O / Wasm / DXContainer / TBD detection.
5. Triple OS / Environment / Vendor enums and parsing (Darwin, Windows, AIX, z/OS, PS4/5, CUDA, AMDHSA, ShaderModel ...).
6. ELFObjectWriter / MCAssembler: Thumb, MIPS, PPC64-TOC, AArch64-MemTag, RISC-V relocation special cases.
7. Builtins.def: 90 MSVC builtins + CGBuiltin MSVC lowering (usable with -fms-extensions).
8. ELF.h: 22 CPUs' relocation / EM / flag tables; MCExpr.h: 110 per-CPU VK_* variants (+ switch code).
9. Driver: offload planning remnants, OpenMP runtime selection, Darwin/AIX/zOS/MSVC branches, ARM/MIPS/x86/SVML/ArmPL options (~530 option lines).
10. Sema OpenMP hooks on every TU (already exact no-ops), OpenCL option setup per target, the one live OMPIRBuilder call
    (getOpenMPDefaultSimdAlign), IRSymtab COFF linker opts.
Large dead files: OMPIRBuilder (7.2k), clang AST OpenMP nodes (~5.5k), TextAPI (3.9k), MicrosoftMangle (4.1k),
MicrosoftCXXABI (4.5k + 0.3k), MS demanglers (3.1k), MSVCPaths (0.7k), Tapi, Minidump, OffloadWrapper, AMDGPUEmitPrintf,
HipStdPar, CGGPUBuiltin, MemorySanitizer / ASan per-CPU parts (sanitizer-only), IR types x86_fp80 / ppc_fp128 / x86_mmx / x86_amx.
