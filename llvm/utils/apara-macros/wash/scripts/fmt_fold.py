#!/usr/bin/env python3
"""arch_fold.py FILE... -- object-format variant of arch_fold.py (APARA uses ELF only) (2026-12-07).
llvm::Triple now knows only UnknownArch and apara, so for every compile these are compile-time constants:
  <expr>.isX86() / isARM() / ... (removed per-CPU predicates)  -> false
  <expr> == Triple::<other CPU>                              -> false
  <expr> != Triple::<other CPU>                              -> true
  switch arms 'case Triple::<other CPU>:'                    -> removed (drop_cases.py logic, one-liners too)
The result is exactly what an APARA triple computed before. Dead code left behind is removed in pass 2."""
import re, sys, subprocess, os
A = 'COFF|DXContainer|GOFF|MachO|SPIRV|Wasm|XCOFF'
PRED = 'isOSBinFormatCOFF|isOSBinFormatGOFF|isOSBinFormatMachO|isOSBinFormatWasm|isOSBinFormatXCOFF|isOSBinFormatDXContainer'
TP = r'(?:(?:llvm::)?Triple::(?:ObjectFormatType::)?|ObjectFormatType::)'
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
