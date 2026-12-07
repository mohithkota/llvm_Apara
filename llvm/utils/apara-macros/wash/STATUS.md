# LLVM wash -- STATUS (read first every session)

Plan: `LLVM_WASH_PLAN.md` (copy of docs/LLVM_WASH_PLAN.md). Branch `apara-llvm-wash`, worktree `~/llvm_src/llvm-wash`,
base `33835a10d`. Coverage build: `~/llvm_src/build_wash_cov` (gcc --coverage, Release+asserts, X86 + APARA, clang/llc/opt).

## W0 -- branch + baseline
- [x] branch / worktree created 2026-12-06 (main checkout untouched; its uncommitted work not in the branch yet)
- [x] coverage build configured (venv cmake + ninja: system cmake 3.13 is too old)
- [ ] coverage build finished
- [ ] measuring set frozen: arsenal train.txt (1,744 programs; 14 entries are 01_preprocessed.c copies that do not
      compile standalone -> skipped); md5 / ticks / oracle baseline with the production build
## W1 -- inventory
- [x] static inventory (scripts/w1_inventory.py -> WASH_LEDGER.md + CSVs)
- [ ] executed-line map: scripts/w1_coverage.sh arsenal/train.txt cov_train 8, then gcov report per file
- [x] coverage train run 2026-12-06 (/home/mohithkota/llvm_src/wash_cov_train): 1,626 compiled, 76 refused, 21 IMEM, 7 errors
- [x] scope widened to every EXECUTED decision file (MachinePipeliner via -apara-swp, clang/lib/CodeGen, ...): 876 files, 6,103 values
- [ ] tripwire: unwashed sites report when reached (W2 adds the macro per site)
## COMMIT RULE (owner 2026-12-06)
Nothing from the wash is committed until `scripts/wash_gate.py` prints `WASH GATE: PASS`: every decision value in
ledger.csv is S / C (proven) / APARA (replaced, with derivation or measurement) / removed / unreachable (STATIC proof), each
with a `why`; no value in the source is missing from the ledger; no replaced value's original line remains.
Coverage NEVER closes a value (owner 2026-12-06: no guarantee for the next program); it only orders the work.
Start: 4,468 open (now 6,103 after the coverage-driven scope) (629 knobs incl. bool switches, 3,639 literals, 200 TTI defaults APARA does not override).
Values the finders cannot see (rules with no number, e.g. "prefer X") are added to ledger.csv by hand during W2.

## Overnight survey 2026-12-07 (owner plan: mark everything first, change later, history later)
- [x] 25 other-CPU back ends removed from the branch (git rm, uncommitted); LLVM_ALL_TARGETS = APARA only
      (RISCV .td kept for TargetParser). APARA-only build: ~/llvm_src/build_wash (llc lists only apara); verified: 60 programs, 57 images byte-identical to the pre-removal build, 3 refused by both, 0 different (scripts/same_images.sh)
- [x] every line of llvm/lib, llvm/include, clang/lib, clang/include classified (survey/check.txt = YES)
- [x] every value row classified F/C/X/N/A/S (U = 0): survey/values_final.csv, survey/LLVM_WASH_SURVEY.xlsx
- [x] atlas survey/COMPONENTS.md, summary survey/SURVEY_SUMMARY.md
- re-run order: scripts/every_line.py -> apply_reads.py -> finalize_rules.py -> make_xlsx.py (venv python)
- verdict files: survey/reads/*.tsv (later file wins; line rules beat file rules beat directory rules)
- TODO next: re-read rule-F knobs (one line each), dir-level S in IR/Support/Sema, history back-trace,
  switch wash_gate.py to values_final.csv (its old ledger.csv is the W1 subset)
## W2..W5 -- change step not started

## Open questions for the owner
- Commit the pending main-checkout work so the wash branch can include it?

## APARA-only removal (owner 2026-12-07: "remove them all, only apara should be built") -- uncommitted
Removed from the branch and from the build (build ~/llvm_src/build_wash; clang / llc / opt / APARAPolicy build):
- LLVM back ends: all 25 other targets; RISC-V .td too (TargetParser tables no longer generated)
- TargetParser: X86 / ARM / AArch64 / RISC-V / CSKY / LoongArch parsers; Host.cpp reduced to "generic" host
- Support: ARM / CSKY / MSP430 / RISC-V attribute parsers, RISCVISAInfo, AMDGPU metadata, ARM EH/WinEH headers
- IR: per-CPU intrinsic tables (Intrinsics{X86,ARM,AArch64,AMDGPU,NVVM,PowerPC,RISCV,...}.td) and every use
  (AutoUpgrade x86/ARM/NVVM/AMDGCN upgrades, ConstantFolding, InstCombine, ValueTracking, Verifier, MSan, ...)
- CodeGen: ARM EHABI exception emitter, WebAssembly EH prepare pass + lowering
- TableGen: x86 / RISC-V / WebAssembly / DirectX emitters (llvm-tblgen); NEON / SVE / MVE / RVV emitters (clang-tblgen)
- clang: per-CPU TargetInfo (Basic/Targets), per-CPU ABI (CodeGen/Targets), per-CPU builtins (tables, emitters,
  Sema checks), per-CPU attribute handlers, x86 multiversioning, AltiVec compares, driver toolchains for every
  OS / CPU (APARA toolchain now derives from ToolChain directly), Arch helpers, CUDA/HIP/OpenMP offload device
  toolchains, 193 x86/ARM/RISC-V/GPU intrinsic headers (35 headers remain: C standard + apara)
Tools: scripts/cut.py (brace-aware function / block removal), scripts/drop_cases.py (switch-case removal)
Verified: images byte-identical to the pre-removal build (scripts/same_images.sh): 60 programs at each step, final 300 programs: 296 identical, 4 refused by both, 0 different.
Still built (not CPUs, owner to decide): object formats COFF / MachO / Wasm / XCOFF / GOFF / DXContainer / SPIR-V
in MC / Object / BinaryFormat; GPU languages CUDA / HLSL / HIP-stdpar in clang; Windows MSVC paths; AST builtin
types of other CPUs (SVE / RVV / PPC MMA / Wasm ref / AMDGPU) and their attribute definitions (Attr.td).

## Independent audit (Sonnet agent, 2026-12-07) -- corrections for next session
- F count is inflated: in a random 25-row F sample only 7-10 are real tuning numbers. The rest are debug flags (S),
  capacities / size caps (C), hook capability defaults (S) and pass on/off switches. Fix the rules: debug / stress /
  verify flags -> S; Small*<N> capacities inside file-level F rules -> C; pass on/off switches -> own class "switch";
  re-run apply_reads + finalize_rules; re-sample 50 rows before trusting the F list.
- Per-CPU code still built (removal NOT complete): TargetParser.cpp (AMDGPU / ARM / AArch64 / RISC-V CPU tables),
  clang Basic/TargetID.cpp (AMDGPU), Driver CommonArgs.cpp + Clang.cpp (per-arch branches), MC/MCObjectFileInfo.cpp
  (EH section by arch), Object/RelocationResolver.cpp + ELF.cpp (per-CPU relocations), IPO/LowerTypeTests.cpp,
  Instrumentation ASan / HWASan (per-arch shadow logic).

## NEXT SESSION -- IMMEDIATE TASK (owner 2026-12-07; up to 2 sessions of budget)
Owner wants COMPLETE TRUST: no unread value may hide another CPU's number.
1. Re-mark by READING, not by rules: every value row in every file built into clang / llc / opt gets a LINE-level
   verdict (F / C / S / X / A / switch / overridden-by-APARA) with a one-line reason; F also: what it decides + whether an
   APARA hook already replaces it. No dir/file-level verdicts, no auto rules; scripts may only collect rows and merge
   verdicts. Built-but-never-executed files: read each, write its duty + why it cannot reach APARA (coverage is not
   proof). Reader = Claude; at most ONE Sonnet agent as independent second checker on samples (not 10 agents).
   Done = every row has a line verdict + a fresh 50-row second-checker sample agrees 100 %.
2. Leftover per-CPU code still built (list in "Independent audit" above): for each file decide "can it pass any value
   into an APARA compile, directly or indirectly (default, table, option, fallback)?" -- yes or unsure -> delete, rebuild,
   same_images; no -> write the duty + proof, check twice (callers + trace from the APARA triple), owner decides.
After 1 + 2: oracle fixes (B1, A1-A5, C1-C4, D1-D2; floats OUT), planner, then value replacement.
ORDER DECIDED (owner + Claude, 2026-12-07): do TASK 2 FIRST (removal changes files / line numbers and deletes rows, so
marking first would go stale). Steps: (a) remove leftover per-CPU code + other object formats (COFF / MachO / Wasm /
XCOFF / GOFF / DXContainer / SPIR-V) + CUDA / HLSL front end, rebuild + same_images after each; (b) re-run the line
survey on the cleaned tree; (c) TASK 1 line-level reading on what remains (target: >= 90 % of rows line-read; the
rest in a named list for a final review).

## Task 2 progress (session 2026-12-07 03:11 IST) -- uncommitted
- removed: AMDGPU TargetParser.cpp, clang TargetID, OffloadBundler, GPU offload tools (linker-wrapper, offload
  packager / bundler, amdgpu-arch, nvptx-arch), CUDA / HIP device action builders, offload-arch helpers
- clang driver: every per-CPU condition in Driver.cpp, ToolChain.cpp, Clang.cpp, CommonArgs.cpp, SanitizerArgs.cpp,
  XRayArgs.cpp, Flang.cpp rewritten to the APARA branch; proof = scripts/cc1_same.sh (driver commands for 8 APARA
  flag sets byte-identical) after every batch + same_images 60 programs: 57 identical, 3 refused by both, 0 different
- Triple: every other architecture removed from Triple::ArchType (UnknownArch + apara only), SubArchType reduced to
  NoSubArch, 42 per-CPU predicates (isX86, isARM, isAArch64, ...) deleted -- the compiler now lists every remaining
  per-CPU site as a build error; fixing them file by file is the rest of Task 2
- tool bug found + fixed: drop_cases.py kept skipping past one-line 'case X: return Y;' labels after a removed group;
  audit of all earlier uses (diff vs 33835a10d): only Triple.cpp was hit (APARA intrinsic prefix "apara", restored)
- OWNER REQUEST (2026-12-07 ~04:30): when the cleanup (Task 2) is complete, a BLIND Sonnet agent verifies that every
  other CPU / GPU is gone and only APARA is left (it gets the tree + the question only, not Claude's notes).
- progress 04:30: Triple::ArchType = {UnknownArch, apara}; per-CPU checks folded (exact for APARA) + dead code removed;
  per-CPU relocation resolvers / ELF relocation names / MIPS-i386 ELF-writer rules / Darwin bitcode CPU types removed;
  ObjectFormatType being cut to {UnknownObjectFormat, ELF} (APARA uses ELF); every step checked with cc1_same.sh +
  same_images (57 identical / 3 refused by both / 0 different each time)
- 2026-12-07 ~05:00: object formats -- every COFF/MachO/Wasm/XCOFF/GOFF/DXContainer/SPIRV check folded to false (fmt_fold.py,
  ClangAttrEmitter emits false for non-ELF formats); verified cc1 IDENTICAL + images 57/0/3. GOFF sources deleted (16 files) + its
  hooks removed (build pending). orphan_clean.py removed 389 unreachable lines after unconditional jumps in 46 files; ONE false
  positive (TargetPassConfig.cpp: the last line of a #define looked like a 'return') -- restored, script fixed, all other runs
  reviewed (case groups or code after an unconditional jump). Format names are still in ObjectFormatType until each format's code
  is deleted. Next: COFF, MachO, Wasm, XCOFF, DXContainer, SPIRV sources one by one, then CUDA/HLSL front end, then blind Sonnet check.
- 2026-12-07 ~06:00: orphan_clean.py had a 2nd defect: a run stopped at the first line starting with '}' and so removed a dead block's
  opener but not its body (7 files no longer compiled; the leftovers were still dead code). Repaired by hand, each to the APARA answer:
  Mangle getCallingConvMangling -> CCM_Other; CGException emitWasmCatchPadBlock -> unreachable, VisitCallExpr -> empty;
  TargetMachine::isLargeGlobalValue -> false; LowerTypeTests::getJumpTableEntrySize -> fatal error; WPD tryICallBranchFunnel -> empty;
  TLOF ELF::Initialize per-CPU EH-encoding switch removed (APARA always took the default arm). The script is RETIRED (exits).
  GOFF removal done. build EXIT 0, cc1 IDENTICAL, images 57/0/3.
- 2026-12-07 05:30-05:34 (clock): XCOFF removal DONE: 17 sources deleted (MC / Object / BinaryFormat / AIXException); XCOFF lowering class, ObjectFileInfo init, MCContext sections+symbols, MCStreamer XCOFF directives, disassembler XCOFF symbol info, AIX archive alignment removed; XCOFF object files are now an invalid file type. build EXIT 0, cc1 IDENTICAL, images 57/0/3. Also MCAsmBackend writer switch reduced to ELF. Next: DXContainer, SPIRV, Wasm, MachO, COFF (largest last), then CUDA/HLSL front end, then blind Sonnet check.
- 2026-12-07 05:39: DXContainer removal DONE: 16 sources deleted (MC writer/streamer/section, Object reader, BinaryFormat, PSVInfo, DXILUpgrade pass, DXILOperationCommon); MCContext / ObjectFileInfo / registry / asm parser / string-table hooks removed. build EXIT 0, cc1 IDENTICAL, images 57/0/3. Next: SPIRV, Wasm, MachO, COFF, then CUDA/HLSL front end, then blind Sonnet check.
- 2026-12-07 05:42: SPIRV object-format removal DONE (5 sources; MCContext / ObjectFileInfo / registry / asm parser hooks). See next line for checks.
  checks: build EXIT 0, cc1 IDENTICAL, images 57/0/3.
- 2026-12-07 05:50: Wasm object-format removal DONE: 19 sources (MC / Object / BinaryFormat / WasmException); Wasm lowering class, MCContext sections+symbols, DWARF Wasm frame base, registry streamers (also leftover XCOFF / GOFF streamer decls) removed; Wasm files are an invalid file type. build EXIT 0, cc1 IDENTICAL, images 57/0/3. STILL TO DO for Wasm: CodeGen Wasm EH (WasmEHFuncInfo, MachineFunction landing-pad index, VarLocBasedImpl wasm locals, IR wasm ref types, clang CGException wasm). Next format: MachO, then COFF.
- 2026-12-07 06:00: MachO removal (core) DONE: 18 sources deleted (MC writer/streamer/sections/symbols/Darwin asm parser+asm info, Object reader+universal+writer, linker-optimization hints); MachO lowering class + object-file-info init; IsDarwin parser mode folded; dSYM lookup (symbolizer, profile correlator), universal-binary paths (coverage reader, C API), DWARF LC_UUID dump / scattered relocs, Sema Mach-O section check, cc1as marker, XRay / ASan Mach-O sections removed; Mach-O files are an invalid file type. build EXIT 0, cc1 IDENTICAL, images 57/0/3. STILL TO DO for MachO: BinaryFormat/MachO.h (still used: BitcodeWriter Darwin header, Swift sections, CGObjCMac, TextAPI), MCStreamer Darwin directives (emitZerofill / emitTBSS / version-min / build-version / data-region), Archive K_DARWIN kinds, Triple isOSDarwin family (OS, not format), llvm/tools/lto getMachOCPUType callers (tool not built). Next: COFF.
- 2026-12-07 08:13: COFF removal (core) DONE: 22 MC / Object sources (COFF writer/streamer/sections/symbols, COFF + MASM asm parsers, COFF reader, import files, module defs, Windows resources, machine flags) + CodeViewDebug / WinException / WinCFGuard emitters + the whole PDB and LogicalView libraries (and tools llvm-pdbutil, llvm-debuginfo-analyzer, their unittests); COFF lowering class + object-file-info init; Windows .pdata/.xdata section helpers stubbed unreachable; ARM64EC symbol map, MSVC constant-pool COMDAT, PDB symbolization, COFF export symbols removed. build EXIT 0, cc1 IDENTICAL, images 57/0/3. STILL TO DO for COFF: BinaryFormat/COFF.h, MCStreamer WinCFI/SEH + emitCOFF* directives, MCWinEH / MCWin64EH, CodeGen WinEHPrepare / WinEHFuncInfo, DebugInfo/CodeView + MSF libs, Archive COFF/EC kinds, MCObjectFileInfo COFFDebug* fields.
- 2026-12-07 08:32: Triple::ObjectFormatType = {UnknownObjectFormat, ELF} (all 7 other formats gone from the enum; last users in Binary.h / SemaChecking / Driver clang-cl fixed). Full rebuild EXIT 0, cc1 IDENTICAL, images 57/0/3. Next: format leftovers (WinEH/WasmEH/CodeView/MSF, MCStreamer Darwin+COFF directives, BinaryFormat MachO/COFF), then CUDA/HLSL front end, then blind Sonnet check.
- 2026-12-07 08:37: MCStreamer COFF symbol directives (beginCOFFSymbolDef..emitCOFFImgRel32), Mach-O directives (n_desc, data_region, version_min, build_version, zerofill, tbss, thumb_func), Darwin version-for-target helpers, Mach-O TLV / zerofill paths in AsmPrinter, MCAsmInfo flags HasMachoZeroFill / HasMachoTBSS / NeedsDwarfSectionOffsetDirective (always false) removed and folded. build EXIT 0, cc1 IDENTICAL, images 57/0/3. Next: MC CodeView (.cv_* directives, CodeViewContext) + WinCFI/SEH, then WinEH/WasmEH in CodeGen.
- 2026-12-07 08:44: MC CodeView (.cv_* directives, CodeViewContext, CV fragments, MCCodeView) and Windows unwind (WinCFI/SEH directives, WinEH frame state, MCWinEH, MCWin64EH) removed. build EXIT 0, cc1 IDENTICAL, images 57/0/3. Next: CodeGen WinEH (WinEHPrepare, WinEHFuncInfo) + Wasm EH, DebugInfo/CodeView + MSF libs, then CUDA/HLSL front end.
- 2026-12-07 08:52: CodeGen Windows/Wasm EH removed: WinEHPrepare pass (+ registrations), WinEHFuncInfo, WasmEHFuncInfo, Wasm landing-pad index, funclet state numbering / block mapping / IP-to-state, StackColoring + PEI catch-object handling. Functions with an MSVC / CoreCLR / Wasm (scoped) personality now stop with a fatal error at MachineFunction setup (they cannot occur in APARA C). build EXIT 0, cc1 IDENTICAL, images 57/0/3. Next: DebugInfo/CodeView + MSF libs, ExceptionHandling enum (WinEH/Wasm/AIX/ARM/ZOS), then CUDA/HLSL front end.
- 2026-12-07 08:54: CodeView no longer used by MC / AsmPrinter (def-range helper, getCodeViewJumpTableInfo removed); clang / llc / opt no longer link DebugInfoCodeView or MSF. Those libs (and ObjectYAML COFF/CodeView parts) remain only for unbuilt tools (yaml2obj, llvm-readobj ...) -> tools cleanup later.
- 2026-12-07 10:17: GPU-language front end, stage 1 DONE: 48 language flags (CUDA, HIP, HLSL, CUDAIsDevice, GPU*, HIPStdPar*, OpenCL*, OpenMP*, SYCL*, RenderScript, OffloadUniformBlock, CL math flags, IncludeDefaultHeader, DeclareOpenCLBuiltins) are now static constexpr at their default value in LangOptionsBase -- the compiler proved no writer is left; 40 GPU options removed from Options.td (whole OpenCL group, SYCL, HIP, CUDA, GPU, OpenMP assume/force/offload/extensions); OpenCL type-width overrides in TargetInfo removed; OpenMP / OpenCL / SYCL / HIP parsing in CompilerInvocation and forwarding in the driver removed; driver offload modes (IsCuda, IsHIP, IsOpenMPDevice, IsRDCMode, offload actions) folded false (static proof: no device tool chain or device builder exists). build EXIT 0, cc1 IDENTICAL, images 57/0/3. cc1_same.sh now also strips the baseline folder path. NEXT (stage 2): fold the ~800 reads of these constants and delete SemaCUDA / SemaHLSL / SemaOpenCL / SemaOpenMP / SemaSYCL / CGCUDA* / CGHLSL* / CGOpenCL* / CGOpenMP* / ParseHLSL / ParseOpenMP, the remaining OpenMP / OpenACC / offload options, Language::CUDA/HIP/HLSL/OpenCL/RenderScript input kinds and types.def entries, offload action builder, OpenACC.
- 2026-12-07 09:59: OWNER DECISION: remove ALL GPU / offload languages from the front end: CUDA, HIP, HLSL, OpenCL, SYCL, OpenMP (offload and plain -fopenmp). Only APARA C should remain. (cc1 baseline moved to ~/llvm_src/wash_baseline; cc1_same.sh updated.)
- 2026-12-07 10:43: DEFECT + REPAIR: lang_fold.py v1 applied its literal-0 rules ((0)->(false), !0->true, 0&&/&&0, digit comparisons) to whole files, not only to the folded flags (420 files touched). Repaired: 365 files with no earlier wash edit restored from HEAD; 55 files rebuilt line by line (difflib against HEAD; wash-edited lines kept) and 8 artifacts reverted by term-level comparison with HEAD (CGObjC, CodeGenFunction, Driver, SanitizerArgs, CompilerInvocation x1, SemaDecl, SemaTemplate, SemaChecking). lang_fold.py v2 only rewrites the flag reads (numeric flags via a marker). Then dead_fold on all changed clang files (Parser.h skipped: dead_fold crashes on it). Build + checks pending.
- 2026-12-07 11:07: lang_fold v2 had a 2nd defect: chains like S.LangOpts.CUDA became S.false (prefix kept); fixed in 133 files by removing the dangling access chain (only before a literal), and the fold pattern now consumes the whole chain. dead_fold unwrapping 'if (true) {..return;}' left a dead OpenCL path in SemaInit CheckVectorType (redeclaration error) -> removed. Full build EXIT 0, cc1 IDENTICAL, images 57/0/3. ~800 flag reads folded. NEXT: delete GPU-language implementation files (CGCUDANV, CGCUDARuntime, CGHLSLRuntime, CGOpenCLRuntime, CGOpenMPRuntime*, CGStmtOpenMP, SemaCUDA, SemaHLSL, SemaSYCL, SemaOpenMP, ParseHLSL, ParseOpenMP, HLSLExternalSemaSource) and their entry points.
- 2026-12-07 11:27: DEFECT + REPAIR: the chain repair regex also collapsed ident.digits text (e.g. 'OpenCL v2.0' -> 'OpenCL 0' in comments / strings); 361 lines restored from HEAD, the other tokens were in removed code. CodeGen GPU runtimes DELETED: CGCUDANV, CGCUDARuntime, CGHLSLRuntime, CGOpenCLRuntime, CGOpenMPRuntime, CGOpenMPRuntimeGPU (~25k lines); CGStmtOpenMP.cpp reduced to 122 entry-point stubs (llvm_unreachable) with stub_file.py (generic getTypeSize kept); every remaining runtime call site (OpenCL types/pipes/samplers/enqueue/__local, CUDA kernel call + device-side name builtin, HLSL entry/buffer, OpenMP threadprivate / declare target / local addr / requires / kmpc cleanup) is now llvm_unreachable or removed. build EXIT 0, cc1 IDENTICAL, images 57/0/3. NEXT: Sema / Parse language files (SemaCUDA, SemaHLSL, SemaSYCL, SemaOpenMP, ParseHLSL, ParseOpenMP, HLSLExternalSemaSource), remaining OpenMP / OpenACC / offload options, input types (.cu/.cl/.hlsl), offload action builder.
- 2026-12-07 11:33: Sema / Parse GPU languages: SemaOpenMP (24k lines -> 247 stubs), SemaCUDA (24 stubs), SemaHLSL, SemaSYCL, ParseOpenMP (43 stubs), ParseHLSL stubbed with stub_file.py; HLSLExternalSemaSource deleted. Kept as exact no-ops (called on every C TU): InitDataSharingAttributesStack, DestroyDataSharingAttributesStack, DiagnoseUnterminatedOpenMPDeclareTarget, MaybeAddCUDAConstantAttr. CUDA target values on the C path (IdentifyCUDATarget in SemaType / SemaDeclAttr) replaced by the constant CFT_HostDevice (the only consumer, CheckCallingConvAttr, no longer reads it); CUDATargetContextRAII in ParseDecl removed. build EXIT 0, cc1 IDENTICAL, images 57/0/3. NEXT: remaining OpenMP / OpenACC / CUDA / HIP / offload driver options, input types (.cu/.cl/.hlsl/.hip), offload action builder, OpenACC.
- 2026-12-07 11:36: GPU input types removed from the driver (cl, clcpp, cuda, hip, hlsl, renderscript, cl-header, cuda/hip fatbin and their preprocessed forms); isCuda / isHIP / isOpenCL / isHLSL now false; DXC stdin default removed. .cu/.cl/.hip/.hlsl files are no longer compiled (treated as unknown linker inputs). build EXIT 0, cc1 IDENTICAL, images 57/0/3.
- 2026-12-07 11:47: 104 more GPU / offload options removed (all of offload / cuda / hip / sycl groups, -fopenmp*, -fopenacc, -nogpulib*, gpulibc, amdgpu-ieee, clang-cl /openmp); list of every removed option in removed_options.txt. opt_fold.py folds driver queries of removed options to their absent value. Offload-only driver helpers (OpenMP runtime / device libc, HIP runtime, Flang offload) reduced to no-ops; offload LTO = none. NOTE: gpubnames (DWARF, not GPU) was caught by the name pattern and restored. -fopenmp is now 'unknown argument'. build EXIT 0, cc1 IDENTICAL, images 57/0/3.
- 2026-12-07 12:00: OpenACC removed (LangOpt constant false, ParseOpenACC stubbed, reads folded). build EXIT 0, cc1 IDENTICAL, images 57/0/3.
- 2026-12-07 12:05: OpenMPOpt module + CGSCC passes removed from every pipeline (they returned at once without the 'openmp' module flag, which nothing sets now) and deleted (OpenMPOpt.cpp ~6k lines); AAExecutionDomain::ID kept in AttributorAttributes (AAIsDead looks it up). build EXIT 0, cc1 IDENTICAL, images 57/0/3. Blind Sonnet check #1 started.
- 2026-12-07 12:12: Blind check #1 done -> wash/reviews/blind_check_1.md (no foreign backend / builtin / ABI code left; ~150 leftover groups, mostly OS/vendor/environment checks evaluated false, MS extensions, foreign constants in shared headers, dead OpenMP/MS/Apple files). Next: OS / environment / vendor cut (same method as the CPU cut).
- 2026-12-07 12:14: OS / environment / vendor cut: Triple OSType / EnvironmentType / VendorType -> Unknown only (92 names removed); 51 predicates -> false, isOSUnknown -> true (os_fold.py + a whitespace-tolerant pass for split method chains); Triple.cpp name tables / static_asserts removed; ELF OS/ABI map -> UnknownOS; clang-cl Win32/PC/MSVC triple parts and AIX host update removed; DarwinSDKInfo and HLSLRuntime.h deleted; Attr.td: TargetHasDLLImportExport -> false, TargetSupportsInitPriority -> true (was !isOSzOS; an emitter shortcut that would have made it false was caught by reading Attr.td and reverted); OSes lists emit false. Full build EXIT 0. DONE -- checks run 18:10: cc1 IDENTICAL, images 57/0/3.
- 2026-12-07 17:46: battery 10% (discharging) -> laptop suspended by battery_guard.sh (owner request); work resumes on wake.
- 2026-12-07 18:14: MC: ARM Thumb-function tracking removed (always false: only ARM set it); per-CPU / Mach-O / COFF symbol-variant kinds removed from MCExpr (VK_X86/ARM/AVR/PPC/Hexagon/WASM/AMDGPU/VE/COFF_*, SECREL, TLVP*, PAGE*) with their name tables and the x86 ABS8 fixup rule. build EXIT 0, cc1 IDENTICAL, images 57/0/3.
- 2026-12-07 18:18: per-CPU driver options removed: all of m_x86 / arm / aarch64 / riscv / ppc / mips (+ m_libc) / sparc / m68k / hexagon (+HVX) / wasm / ve / loongarch / amdgpu feature groups (~460 options), -ffixed-x/g/o/l/i/a/d<N>, -fcall-saved-x<N>, -mexecute-only; removed_options.txt updated. -msse2 etc. now 'unknown argument'. build EXIT 0, cc1 IDENTICAL, images 57/0/3. Blind check #2 started.
- 2026-12-07 18:40: Blind check #2 -> wash/reviews/blind_check_2.md. Fixed its reachable items: -fveclib accepts only 'none' (Accelerate/libmvec/MASSV/SVML/SLEEF/Darwin/ArmPL removed); x86 branch-align options + addX86AlignBranchArgs + /QIntel-jcc-erratum removed; llc/opt cl::opts large-data-threshold (x86-64), relax-elf-relocations (x86 GOTPCRELX), ignore-xcoff-visibility, xcoff-traceback-table, mxcoff-roptr removed (TargetOptions defaults equal the old cl::init values); -exception-model arm/wineh/wasm removed; OpenCL / OpenCL C++ / HLSL language standards removed and cc1 -x cl/clcpp/cuda/hip/hlsl/renderscript (+ .cl/.cu/.hip/.hlsl extensions) rejected; OpenMP assumption strings, opt's foreign pass-name prefixes / NVVM-AMDGPU exceptions, per-target OpenCL option setup removed. build EXIT 0, cc1 IDENTICAL, images 57/0/3.
- 2026-12-07 18:54: Microsoft / Apple bit-field layout triggers removed: #pragma ms_struct handler, ms_struct attribute (now 'unknown attribute ignored'), -mms-bitfields / -mno-ms-bitfields, LangOpt MSBitfields constant false; RecordDecl::isMsStruct -> false. (Only source that asked for MS layout changes: it now gets the normal layout.) build EXIT 0, cc1 IDENTICAL, images 57/0/3.
- 2026-12-07 18:58: dead GPU files deleted: CGGPUBuiltin, AMDGPUEmitPrintf, AMDGPUMetadataVerifier, HipStdPar pass library (+ registrations), IntrinsicsVEVL.gen.td. build EXIT 0, cc1 IDENTICAL, images 57/0/3.
- 2026-12-07 19:02: Microsoft C++ ABI removed: AST/MicrosoftCXXABI.cpp, AST/MicrosoftMangle.cpp, CodeGen/MicrosoftCXXABI.cpp (~8.9k lines) deleted; the 3 selection sites (ASTContext createCXXABI / createMangleContext / createDeviceMangleContext, CodeGenModule createCXXABI) are llvm_unreachable (Microsoft ABI can no longer be selected: MSVC environment folded false, -fc++-abi=microsoft rejected); 3 CXXRecordDecl MS accessors stubbed.
- 2026-12-07 19:05: Apple TextAPI (.tbd) readers removed from Object (TapiFile, TapiUniversal deleted; .tbd files are an invalid file type); clang / llc / opt no longer link LLVMTextAPI. NOT removed (deep, dead for apara C): OpenMP AST node classes + Frontend/OpenMP enums + OMPIRBuilder (the clang AST schema depends on the OMP enums; nodes can no longer be created), Microsoft demangler (generic llvm::demangle path), x86_fp80 / ppc_fp128 / x86_mmx / x86_amx IR types and their libcall arms (core IR types; APARA never creates them).
- 2026-12-07 19:05: final blind check #3 started.
- 2026-12-07 19:20: Final blind check #3 -> reviews/blind_check_3.md: nothing from another CPU/GPU/format/OS/language does real work in an apara C compile. Removed after it: vec-extabi (AIX), no-type-check (Wasm), MachO atexit-dtor option (+ CGPassBuilderOption field). Values from other platforms' defaults listed for the owner in VALUES_FOR_OWNER.md (not changed: value phase). build EXIT 0, cc1 IDENTICAL, images 57/0/3. TASK 2 COMPLETE except the deep dead weight listed in blind_check_3.md (OpenMP AST/IR builder, MS demangler / VFTable / record layout, Flang / offload wrapper).
- 2026-12-07 19:51: FULL image check (all 1730 programs of cov_train_list, same_images_par.sh, A = pre-wash build, B = washed build): identical 1626, different 0, both-failed 104 (all 104 with the same refusal message in both builds). Owner approved commit + push (snapshot repo github.com/mohithkota/llvm_Apara, public by owner's choice).
