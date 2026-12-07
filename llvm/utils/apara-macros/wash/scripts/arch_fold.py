#!/usr/bin/env python3
"""arch_fold.py FILE... -- pass 1 of the APARA-only Triple cut (2026-12-07).
llvm::Triple now knows only UnknownArch and apara, so for every compile these are compile-time constants:
  <expr>.isX86() / isARM() / ... (removed per-CPU predicates)  -> false
  <expr> == Triple::<other CPU>                              -> false
  <expr> != Triple::<other CPU>                              -> true
  switch arms 'case Triple::<other CPU>:'                    -> removed (drop_cases.py logic, one-liners too)
The result is exactly what an APARA triple computed before. Dead code left behind is removed in pass 2."""
import re, sys, subprocess, os
A = open('/tmp/claude-1000/s/097635435354/scratchpad/archs.txt').read().strip()
PRED = ('isWindowsArm64EC|isPS4|isPS5|isPS|isDXIL|isSPIR|isSPIRV|isSPIRVLogical|isNVPTX|isAMDGCN|isAMDGPU|isThumb|'
        'isARM|isArmT32|isArmMClass|isAArch64|isLoongArch32|isLoongArch64|isLoongArch|isMIPS32|isMIPS64|isMIPS|isPPC|'
        'isPPC32|isPPC64|isPPC64ELFv2ABI|isPPC32SecurePlt|isRISCV32|isRISCV64|isRISCV|isSPARC32|isSPARC64|isSPARC|'
        'isSystemZ|isX86|isVE|isWasm|isCSKY|isArm64e|isX32|isBPF')
TP = r'(?:(?:llvm::)?Triple::(?:ArchType::)?|ArchType::)'
CHAIN = r'(?:[A-Za-z_]\w*(?:<[^<>()]*>)?(?:\((?:[^()]|\([^()]*\))*\))?(?:\.|->|::))+'
pred = re.compile(r'(?:!\s*)?' + CHAIN + r'(?:' + PRED + r')\((?:[^()]|\([^()]*\))*\)')
LHS = r'(?:' + CHAIN + r'[A-Za-z_]\w*(?:\((?:[^()]|\([^()]*\))*\))?|[A-Za-z_]\w*)'
cmp_ = re.compile(LHS + r'\s*(==|!=)\s*' + TP + r'(?:' + A + r')\b')
cmp2 = re.compile(TP + r'(?:' + A + r')\s*(==|!=)\s*' + LHS)
one = re.compile(r'^\s*case ' + TP + r'(?:' + A + r')\s*:\s*(return [^;]*;|break;)\s*(//.*)?$')   # label + statement on ONE line only
here = os.path.dirname(os.path.abspath(__file__))
for f in sys.argv[1:]:
    s = open(f).read(); o = s
    def p(m):
        g = m.group(0); lead = g[:len(g) - len(g.lstrip())]
        return lead + ('true' if g.lstrip().startswith('!') else 'false')
    s = pred.sub(p, s)
    s = cmp_.sub(lambda m: 'false' if m.group(1) == '==' else 'true', s)
    s = cmp2.sub(lambda m: 'false' if m.group(1) == '==' else 'true', s)
    s = '\n'.join(l for l in s.split('\n') if not one.match(l))
    if s != o:
        open(f, 'w').write(s)
    subprocess.run([sys.executable, os.path.join(here, 'drop_cases.py'), f, r'case ' + TP + r'(' + A + r')\b'],
                   stdout=subprocess.DEVNULL)
    print(f, 'changed' if open(f).read() != o else 'unchanged')
