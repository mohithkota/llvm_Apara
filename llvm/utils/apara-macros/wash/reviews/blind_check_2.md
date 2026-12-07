# Blind Sonnet check #2 (2026-12-07 ~18:30) -- summary
Per-CPU code essentially gone (Triple parses only "apara", ELF only, Targets.cpp only APARA, default ABI info).
8 stubbed files (CGStmtOpenMP, ParseOpenMP, ParseOpenACC, ParseHLSL, SemaOpenMP, SemaCUDA, SemaHLSL, SemaSYCL).
Reachable leftovers reported:
1. addX86AlignBranchArgs (-malign-branch*, -mbranches-within-32B-boundaries) forwards -x86-* to llc.
2. -fveclib values SVML / LIBMVEC-X86 / SLEEF / ArmPL / Darwin_libsystem_m (+ TLI vector tables).
3. CommandFlags cl::opts: XCOFF traceback / visibility / read-only pointers, x86_64 large-data threshold,
   WebAssembly EH, x86 GOTPCRELX (+ llc.cpp XCOFFReadOnlyPointers).
4. ~210 foreign option lines left in Options.td.
5. LangStandards: opencl*, openclcpp*, hlsl* standards still accepted by -std=.
6. TargetInfo: MaxOpenCLWorkGroupSize, OpenCL options setup per target (setSupportedOpenCLOpts ...).
7. Assumptions.cpp: omp_* / ompx_* assumption strings.
Unsure: opt.cpp pass-name prefix list of other targets; ParsePragma omp / CUDA / RISC-V / MS handlers;
SemaDeclAttr calling-convention attribute map; DataLayout mangling modes (GOFF/MachO/WinCOFF/XCOFF);
driver OpenMP/HIP offload action building; Flang tool; MS pragmas.
Dead weight (~20k lines): OMPIRBuilder, MicrosoftCXXABI, MicrosoftMangle, TextAPI, AMDGPUEmitPrintf, CGGPUBuiltin,
MSVCPaths, MS demangler; OpenMP AST / serialization arms (~3.5k); PPCF128 libcall arms; Wasm EH in SelectionDAGBuilder;
TargetCXXABI foreign enumerators; IntrinsicsVEVL.gen.td (unreferenced).
