# Values that still come from other platforms' conventions (found by blind check #3) -- owner decision needed
These are not other-CPU code; they are default VALUES that reach an apara C compile. Per the plan (mark first,
change values later) they are NOT changed yet.
1. clang TargetInfo base default UserLabelPrefix = "_" (Mach-O / COFF-x86 convention). APARATargetInfo does not override it,
   so __USER_LABEL_PREFIX__ is "_" for apara (ELF normally uses ""). IR mangling (DataLayout m:e) is already correct.
2. llvm TargetLoweringBase::InitLibcalls: half-float conversion libcall names __gnu_h2f_ieee / __gnu_f2h_ieee (GNU libgcc
   names) applied unconditionally. Only matters if f16 conversions are lowered to libcalls.
3. clang ToolChain::useRelaxRelocations(): value comes from the CMake macro ENABLE_X86_RELAX_RELOCATIONS (decides whether
   -mrelax-relocations=no is forwarded).
4. llvm TargetLibraryInfo::initialize: which C library functions APARA has (bcmp unavailable, exp10*, memset_pattern*,
   msvc new/delete, iprintf/small_printf, vec_malloc ... all marked unavailable by the generic Linux-style rules).
   This decides which libcalls the optimizer may create -> should become an explicit APARA libc list.
5. clang InitHeaderSearch: host Unix include dirs /usr/local/include, /usr/include are searched (host rule for an embedded target).
6. clang TargetInfo base: Ibm128Format = PPCDoubleDouble, MaxOpenCLWorkGroupSize etc. -- inert (never read for apara).
