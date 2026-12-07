#!/usr/bin/env python3
"""lang_fold.py FILE... -- APARA wash (2026-12-07): replace reads of the removed language flags (now static constexpr in
LangOptionsBase, see LangOptions.h) by their constant value, then simplify literal integer comparisons.
Exact: the flags are compile-time constants, the replaced accessors (getLangOpts(), LangOpts, LO, ...) have no side
effects. Only reads through a LangOptions object are replaced. Run dead_fold.py afterwards."""
import re, sys
B = {'CUDA':'false','HIP':'false','HLSL':'false','CUDAIsDevice':'false','CUDAAllowVariadicFunctions':'false',
 'GPURelocatableDeviceCode':'false','GPUAllowDeviceInit':'false','GPUDeferDiag':'false','GPUExcludeWrongSideOverloads':'false',
 'HIPUseNewLaunchAPI':'false','HIPStdPar':'false','HIPStdParInterposeAlloc':'false','GPUDeviceApproxTranscendentals':'false',
 'OpenCL':'false','OpenCLCPlusPlus':'false','OpenCLGenericAddressSpace':'false','OpenCLPipes':'false','OpenMPSimd':'false',
 'OpenMPUseTLS':'false','OpenMPIsTargetDevice':'false','OpenMPCUDAMode':'false','OpenMPIRBuilder':'false',
 'OpenMPOptimisticCollapse':'false','OpenMPThreadSubscription':'false','OpenMPTeamSubscription':'false',
 'OpenMPNoThreadState':'false','OpenMPNoNestedParallelism':'false','OpenMPOffloadMandatory':'false','OpenMPForceUSM':'false',
 'RenderScript':'false','SYCLIsDevice':'false','SYCLIsHost':'false','OffloadUniformBlock':'false','FastRelaxedMath':'false',
 'CLNoSignedZero':'false','CLUnsafeMath':'false','IncludeDefaultHeader':'false','DeclareOpenCLBuiltins':'false',
 'OpenACC':'false','OpenMPExtensions':'true','CUDAHostDeviceConstexpr':'true'}
N = {'OpenCLVersion':'0','OpenCLCPlusPlusVersion':'0','OpenMP':'0','OpenMPCUDANumSMs':'0','OpenMPCUDABlocksPerSM':'0',
 'OpenMPCUDAReductionBufNum':'1024','OpenMPTargetDebug':'0','GPUMaxThreadsPerBlock':'1024'}
OBJ = r'(?<![\w.>])(?:[A-Za-z_]\w*(?:\(\))?(?:\.|->))*(?:getLangOpts\(\)|(?:LangOpts|LO|LangOpt|LangOptions|LangOptsRef)\b)\s*(?:\.|->)\s*'  # whole access chain (v2 fix)
def fold(s):
    # Only the flag reads themselves are rewritten. Numeric flags become a marker first, so that the comparison /
    # boolean-context rules below can never touch any other literal in the file (a 2026-12-07 defect did exactly that).
    for k, v in B.items():
        s = re.sub(OBJ + k + r'\b(?!\s*=[^=])', v, s)
    for k, v in N.items():
        s = re.sub(OBJ + k + r'\b(?!\s*=[^=])', '@@N' + v + '@@', s)
    M = r'@@N(\d+)@@'
    s = re.sub(M + r'\s*(>=|<=|==|!=|>|<)\s*(\d+)\b(?!\s*[*/%+-])',
               lambda m: 'true' if eval(m.group(1) + m.group(2) + m.group(3)) else 'false', s)
    s = re.sub(r'(?<![\w.])(\d+)\s*(>=|<=|==|!=|>|<)\s*' + M,
               lambda m: 'true' if eval(m.group(1) + m.group(2) + m.group(3)) else 'false', s)
    s = re.sub(r'!\s*@@N0@@', 'true', s)
    s = re.sub(r'\(\s*@@N0@@\s*\)', '(false)', s)
    s = re.sub(r'(&&|\|\|)\s*@@N0@@', r'\1 false', s)
    s = re.sub(r'@@N0@@\s*(&&|\|\|)', r'false \1', s)
    s = re.sub(M, r'\1', s)
    return s
for f in sys.argv[1:]:
    o = open(f).read(); s = fold(o)
    if s != o:
        open(f, 'w').write(s); print(f)
