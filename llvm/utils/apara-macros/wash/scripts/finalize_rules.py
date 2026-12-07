#!/usr/bin/env python3
"""finalize_rules.py -- after apply_reads.py: rows still without a hand verdict get a RULE verdict (column method=rule),
rows with a hand verdict get method=hand. Rule order (first match wins):
  APARA files -> A ; TTI / target-hook default returns -> F (APARA overrides -> 'A-over') ;
  cl::opt knob -> C if its line / description names a compile-time cap, else F ;
  SmallVector / SmallSet / reserve / alignas / bit-field -> C / S ; operand index / PHI size / assert / ==2 structure -> S ;
  remaining number in a comparison inside an optimisation file -> U (to be read by hand).
Writes survey/values_final.csv; prints counts only."""
import csv, re, os
from collections import Counter
W = 'llvm/utils/apara-macros/wash'
apara_over = {r['hook'] for r in csv.DictReader(open(f'{W}/tti_defaults.csv')) if r['apara_overrides'] == 'yes'}
CAP = re.compile(r'(Depth|Limit|MaxIter|Iteration|Visit|Scan|Walk|Search|Recurs|Steps|Lookup|NumUses|Budget.*[Cc]ompile|Cap\b|'
                 r'max-?(depth|iter|steps|scan|visit|walk|uses|lookups|search|deps|bb|blocks?-?scan)|compile.?time|scanlimit|walklimit)', re.I)
STRUCT = re.compile(r'(getOperand|getArgOperand|getNumOperands|NumOperands|getNumIncoming|getNumSuccessors|PHINode::Create|'
                    r'CreatePHI|assert\(|hasNUses|hasNPredecessors|Op<|operator new|std::array<|std::get<|\[\]|::Op|'
                    r'isIntegerTy\(|getIntNTy|getIntN\(|getConstant\(|getNode\(|MVT::|\bEVT\b|ISD::|getValueType|SizeInBits|APInt|countl_|countr_|Log2|getTargetConstant|SDValue|SDNode|MachineOperand::|getImm\(|setImm\(|addImm\(|getReg\(|ElementCount|getVectorNumElements|getNumElements|alignTo|Align\(|<< ?\d|>> ?\d|& ?0x|\* ?8\b|/ ?8\b|% ?8\b|Bits|Width|indent\()')
SMALL = re.compile(r'(Small(Vector|PtrSet|Set|DenseMap|DenseSet|MapVector|SetVector|String|BitVector|PriorityWorklist)|reserve\(|alignas|: ?\d+;|PointerIntPair|PointerSumType)')
fn_cache = {}
def enclosing(f, i):
    if f not in fn_cache: fn_cache[f] = open(f, errors='replace').read().split('\n')
    L = fn_cache[f]
    for j in range(i - 1, max(0, i - 400), -1):
        m = re.match(r'^\s*(?:[\w:<>,\*&]+\s+)+(\w+)\s*\(', L[j])
        if m and L[j].rstrip().endswith(('{', ')', 'const {', 'const')): return m.group(1)
    return ''
KN = {}
for k in csv.DictReader(open(f'{W}/knobs.csv')):
    KN.setdefault(os.path.normpath('llvm/' + k['file']), []).append((int(k['line']), k['flag'] or k['var'], k['desc']))
def knob_desc(f, i):
    best = None
    for ln, fl, d in KN.get(f, []):
        if ln <= i <= ln + 10 and (best is None or ln > best[0]): best = (ln, fl, d)
    return f'-{best[1]}: {best[2]}' if best else ''
out = []; cnt = Counter()
rows = list(csv.DictReader(open(f'{W}/survey/values_read.csv')))
for r in rows:
    if r['read']:
        r['method'] = 'hand'
    else:
        f, c, n = r['file'], r['code'], r['number']; k = None
        if 'lib/Target/APARA' in f or 'Targets/APARA' in f: k = 'A'
        elif re.search(r'(TargetTransformInfoImpl\.h|BasicTTIImpl\.h|CodeGen/TargetLowering\.h|TargetLoweringBase\.cpp|TargetInstrInfo\.(h|cpp)|TargetRegisterInfo\.h|TargetSubtargetInfo\.(h|cpp)|TargetFrameLowering\.h)$', f) \
                and re.search(r'return\s', c):
            fn = enclosing(f, int(r['line']))
            k = 'A' if fn in apara_over else 'F'
            r['note'] = f'default answer of target hook {fn}' + (' (APARA overrides it)' if k == 'A' else ' (APARA does not override: foreign default)')
        elif 'cl::init' in c or 'cl::opt' in c:
            k = 'C' if CAP.search(c) else 'F'
            r['note'] = knob_desc(f, int(r['line'])) or r.get('note', '')
        elif f.endswith('.td') and re.match(r'^\s*(def|let|class|defm|list|bits|field|int|string|bit)\b', c): k = 'S'
        elif r['class'] == 'S?' or STRUCT.search(c) or re.match(r'^\s*\w+\s*=\s*[-~(]*\s*\d+[uUlL]*\s*(<<\s*\d+\s*)?\)?\s*,?\s*$', c) \
                or re.match(r'^\s*(case\b|HANDLE_|DEF|ENUM|LANGOPT|CODEGENOPT|TARGET_|BUILTIN|OPTION|X\(|ATTR)', c): k = 'S'
        elif SMALL.search(c): k = 'C'
        elif r['class'] == 'X': k = 'X'
        elif r['class'] == 'C?': k = 'C'
        else: k = 'U'
        r['read'] = k; r['method'] = 'rule'
    cnt[(r['method'], r['read'])] += 1
with open(f'{W}/survey/values_final.csv', 'w', newline='') as fh:
    w = csv.DictWriter(fh, list(rows[0].keys())); w.writeheader(); w.writerows(rows)
print(' '.join(f'{m}:{k}={v}' for (m, k), v in sorted(cnt.items())))
