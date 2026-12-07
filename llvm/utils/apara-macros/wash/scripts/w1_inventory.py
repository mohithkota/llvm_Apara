#!/usr/bin/env python3
"""W1 inventory of the APARA LLVM wash (docs/LLVM_WASH_PLAN.md).

Run from the llvm/ directory of the wash worktree:
  python3 utils/apara-macros/wash/scripts/w1_inventory.py
Inputs : wash_middle_passes_20261206.txt, wash_backend_passes_20261206.txt (passes that actually run for APARA).
Outputs: utils/apara-macros/wash/
  pass_files.csv     pass -> source file(s) (unmapped passes listed with file '?')
  knobs.csv          every numeric cl::opt in those files (file:line, name, default, class guess)
  literals.csv       every numeric literal (not 0/1) inside a comparison / return / min / max in those files
  tti_defaults.csv   every TTI / BasicTTI default hook with a numeric or cost answer; APARA override yes/no
  files.csv          per file: lines, knobs, literals  (= the W2 reading list)
Class guesses are a first pass only (C if the name/description says limit/cap/max-depth/budget for analysis
effort, else F); W2 reading decides the final class S / C / F.
"""
import csv, os, re, sys
from collections import defaultdict

ROOT = os.getcwd()
WASH = os.path.join(ROOT, 'utils/apara-macros/wash')
SRC_DIRS = ['lib/Analysis', 'lib/Transforms', 'lib/CodeGen', 'lib/Passes', 'lib/Target/APARA',
            'include/llvm/Analysis', 'include/llvm/Transforms', 'include/llvm/CodeGen']


def files_under(dirs, exts=('.cpp', '.h', '.def', '.inc')):
    for d in dirs:
        for dp, _, fs in os.walk(os.path.join(ROOT, d)):
            for f in fs:
                if f.endswith(exts):
                    yield os.path.relpath(os.path.join(dp, f), ROOT)


def read(p):
    with open(os.path.join(ROOT, p), errors='replace') as fh:
        return fh.read()


ALL = list(files_under(SRC_DIRS))
TEXT = {p: read(p) for p in ALL}

# ---------- 1. pass -> files ----------
reg = read('lib/Passes/PassRegistry.def')
reg_map = {}
for m in re.finditer(r'"([\w-]+)"\s*,\s*"?(\w+)"?', reg):
    reg_map.setdefault(m.group(1), m.group(2))
for m in re.finditer(r'PASS\("([\w-]+)",\s*(\w+)', reg):
    reg_map.setdefault(m.group(1), m.group(2))


def files_defining_class(cls):
    cls = re.sub(r'<.*', '', cls)
    pat = re.compile(r'\b' + re.escape(cls) + r'::(run|runImpl|run[A-Z]\w*)\s*\(')
    hits = [p for p in ALL if p.endswith('.cpp') and pat.search(TEXT[p])]
    if not hits:
        pat2 = re.compile(r'(class|struct)\s+' + re.escape(cls) + r'\b[^;]*\{')
        hits = [p for p in ALL if pat2.search(TEXT[p])]
    return hits


rows = []
for name in open(os.path.join(WASH, 'wash_middle_passes_20261206.txt')).read().split():
    cls = reg_map.get(name)
    if name.startswith('APARA'):
        fs = [p for p in ALL if 'Target/APARA' in p and re.search(r'\b' + name + r'\b', TEXT[p]) and p.endswith('.cpp')]
    elif cls:
        fs = files_defining_class(cls)
    else:
        fs = []
    rows.append(('middle', name, cls or '', ';'.join(sorted(set(fs))) or '?'))

for name in [l.strip() for l in open(os.path.join(WASH, 'wash_backend_passes_20261206.txt')) if l.strip()]:
    q = re.escape(name)
    pat = re.compile(r'"' + q + r'"')
    fs = [p for p in ALL if p.endswith(('.cpp', '.h')) and pat.search(TEXT[p])]
    rows.append(('backend', name, '', ';'.join(sorted(set(fs))) or '?'))

with open(os.path.join(WASH, 'pass_files.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['stage', 'pass', 'class', 'files']); w.writerows(rows)

# Files in scope: pass files + the generic cost / target-answer headers that every pass consults.
SCOPE = set()
for r in rows:
    for f in r[3].split(';'):
        if f != '?':
            SCOPE.add(f)
SCOPE |= {'include/llvm/Analysis/TargetTransformInfoImpl.h', 'include/llvm/CodeGen/BasicTTIImpl.h',
          'include/llvm/CodeGen/TargetLowering.h', 'lib/CodeGen/TargetLoweringBase.cpp',
          'include/llvm/CodeGen/TargetInstrInfo.h', 'lib/CodeGen/TargetInstrInfo.cpp',
          'include/llvm/CodeGen/TargetRegisterInfo.h', 'lib/CodeGen/TargetRegisterInfo.cpp',
          'include/llvm/CodeGen/TargetSubtargetInfo.h', 'lib/CodeGen/TargetSubtargetInfo.cpp',
          'lib/Passes/PassBuilderPipelines.cpp', 'lib/CodeGen/TargetPassConfig.cpp',
          'lib/Analysis/InlineCost.cpp', 'lib/Analysis/ScalarEvolution.cpp', 'lib/Analysis/ValueTracking.cpp',
          'lib/Transforms/Utils/SimplifyCFG.cpp', 'lib/Transforms/Utils/LoopUnrollRuntime.cpp',
          'lib/Transforms/Utils/LoopPeel.cpp', 'lib/Transforms/Utils/LoopUnroll.cpp',
          'lib/Transforms/Vectorize/VPlan.cpp', 'lib/Transforms/Vectorize/LoopVectorizationLegality.cpp',
          'lib/CodeGen/SelectionDAG/DAGCombiner.cpp', 'lib/CodeGen/SelectionDAG/SelectionDAGBuilder.cpp',
          'lib/CodeGen/SelectionDAG/TargetLowering.cpp', 'lib/CodeGen/SelectionDAG/SelectionDAGISel.cpp',
          'lib/CodeGen/SelectionDAG/ScheduleDAGRRList.cpp', 'lib/CodeGen/MachineScheduler.cpp',
          'lib/CodeGen/RegAllocGreedy.cpp', 'lib/CodeGen/SplitKit.cpp', 'lib/CodeGen/CalcSpillWeights.cpp',
          'lib/CodeGen/InlineSpiller.cpp', 'lib/CodeGen/RegAllocEvictionAdvisor.cpp',
          'lib/CodeGen/MachineBlockPlacement.cpp', 'lib/CodeGen/TailDuplicator.cpp'}
# InstCombine / SROA / VPlan are spread over several files of one directory: take the whole directory.
# Analyses and utilities are called lazily by the passes (MemorySSA, BasicAA, LAA, Utils/*): whole directories.
for d in ['lib/Transforms/InstCombine', 'lib/Transforms/Vectorize', 'lib/Target/APARA', 'lib/Analysis',
          'lib/Transforms/Utils', 'lib/CodeGen/SelectionDAG']:
    SCOPE |= {p for p in ALL if p.startswith(d) and p.endswith(('.cpp', '.h'))}
# Coverage-driven scope (after w1_gcov_report.py): every EXECUTED file in a directory that makes code decisions.
# Language / IR infrastructure (Sema, AST, Lex, Parse, IR, ADT, Support, MC ...) is listed in INFRA.md instead.
DECISION_DIRS = ('lib/Analysis/', 'lib/Transforms/', 'lib/CodeGen/', 'lib/Passes/', 'lib/Target/APARA/',
                 'include/llvm/Analysis/', 'include/llvm/Transforms/', 'include/llvm/CodeGen/',
                 '../clang/lib/CodeGen/', '../clang/lib/Driver/', '../clang/lib/Frontend/CompilerInvocation',
                 '../clang/include/clang/Basic/CodeGenOptions', '../clang/include/clang/Driver/Options')
EXF = os.path.join(WASH, 'executed_files.csv')
if os.path.exists(EXF):
    for r in csv.DictReader(open(EXF)):
        f = r['file']
        if f.startswith(DECISION_DIRS) and os.path.exists(os.path.join(ROOT, f)):
            SCOPE.add(f)
            if f not in TEXT:
                TEXT[f] = read(f)
SCOPE = sorted(p for p in SCOPE if p in TEXT)

# ---------- 2. named knobs ----------
CAP_WORDS = re.compile(r'(limit|cap|depth|budget|max.?(iter|step|scan|visit|walk|uses|search|block|inst|lookup)|'
                       r'threshold for compile|compile.?time|scan|walk|search)', re.I)
optre = re.compile(r'(static\s+)?cl::opt<([^>]+)>\s*(\w+)\s*\((.*?)\);', re.S)
knobs = []
for p in SCOPE:
    t = TEXT[p]
    for m in optre.finditer(t):
        typ, var, body = m.group(2).strip(), m.group(3), m.group(4)
        init = re.search(r'cl::init\(([^()]*(\([^()]*\))?[^()]*)\)', body)
        if not init or 'string' in typ:
            continue
        val = init.group(1).strip()
        flag = re.search(r'"([^"]+)"', body)
        desc = re.search(r'cl::desc\(((?:\s*"(?:[^"\\]|\\.)*"\s*)+)\)', body)
        desc = re.sub(r'"\s*"', '', desc.group(1)).strip().strip('"') if desc else ''
        line = t.count('\n', 0, m.start()) + 1
        guess = 'C?' if CAP_WORDS.search((flag.group(1) if flag else '') + ' ' + desc) else 'F?'
        if 'Target/APARA' in p:
            guess = 'APARA'
        knobs.append([p, line, var, flag.group(1) if flag else '', typ, val, guess, desc[:160]])
with open(os.path.join(WASH, 'knobs.csv'), 'w', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['file', 'line', 'var', 'flag', 'type', 'default', 'class_guess', 'desc']); w.writerows(knobs)

# ---------- 3. unnamed numeric literals in decisions ----------
lit_ctx = re.compile(r'(<=?|>=?|==|!=)\s*(-?\d+(\.\d+)?)[uUlLfF]*\b|\b(-?\d+(\.\d+)?)[uUlLfF]*\s*(<=?|>=?)(?!<|>)|'
                     r'return\s+(-?\d+(\.\d+)?)[uUlLfF]*\s*;|std::(min|max)\([^;]*?\b(\d+)[uU]?\b|'
                     r'(\d+)\s*\*\s*TTI::TCC_\w+|TTI::TCC_\w+\s*\*\s*(\d+)')
lits = []
for p in SCOPE:
    if 'Target/APARA' in p:
        continue
    for i, l in enumerate(TEXT[p].split('\n'), 1):
        s = l.strip()
        if s.startswith(('//', '*', '#include', '#define', 'static cl::opt', 'cl::')) or 'assert(' in s \
                or 'getOperand(' in s and '==' not in s:
            continue
        for m in lit_ctx.finditer(l):
            nums = [g for g in m.groups() if g and re.fullmatch(r'-?\d+(\.\d+)?', g)]
            for n in nums:
                if n in ('0', '1', '-1', '0.0', '1.0'):
                    continue
                if re.search(r'getNumOperands\(\)|size\(\)|getBitWidth|getScalarSizeInBits|Bits?\b|Width', l) \
                        and n in ('2', '8', '16', '32', '64', '128'):
                    tag = 'S?'          # bit widths / operand counts: probably semantics
                else:
                    tag = 'F?'
                lits.append([p, i, n, tag, s[:180]])
with open(os.path.join(WASH, 'literals.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['file', 'line', 'value', 'class_guess', 'code']); w.writerows(lits)

# ---------- 4. TTI default hooks and APARA overrides ----------
KW = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'assert', 'isa', 'cast', 'dyn_cast', 'static_cast'}


def methods(t):
    """Yield (name, start, body) for every method definition with a body (balanced parens and braces)."""
    for m in re.finditer(r'\b(\w+)\s*\(', t):
        name = m.group(1)
        if name in KW:
            continue
        ls = t.rfind('\n', 0, m.start()) + 1
        pre = t[ls:m.start()]
        if not re.match(r'^\s+(virtual\s+|static\s+)?[\w:<>,\*&\s]+\s$', pre) or '=' in pre or 'return' in pre:
            continue
        i = m.end(); d = 1
        while d and i < len(t):
            d += {'(': 1, ')': -1}.get(t[i], 0); i += 1
        j = re.match(r'\s*(const\s*)?(override\s*)?(final\s*)?\{', t[i:])
        if not j:
            continue
        k = i + j.end(); d = 1
        while d and k < len(t):
            d += {'{': 1, '}': -1}.get(t[k], 0); k += 1
        yield name, m.start(), t[i + j.end():k]


apara = TEXT['lib/Target/APARA/APARATargetTransformInfo.h']
apara_over = {n for n, _, _ in methods(apara)}
tti = []
for p in ['include/llvm/Analysis/TargetTransformInfoImpl.h', 'include/llvm/CodeGen/BasicTTIImpl.h']:
    t = TEXT[p]
    for name, st, body in methods(t):
        nums = [n for n in re.findall(r'(?<![\w.])(\d+(?:\.\d+)?)(?![\w.])', body) if n not in ('0', '1')]
        tcc = re.findall(r'TTI::TCC_\w+', body)
        rets = sorted(set(r.strip() for r in re.findall(r'return\s+([^;]{1,60});', body)))
        line = t.count('\n', 0, st) + 1
        tti.append([p, line, name, ' | '.join(rets)[:120] or ('nums:' + ' '.join(sorted(set(nums)))[:60]),
                    ' '.join(sorted(set(tcc))),
                    'yes' if name in apara_over else 'no', body.count('\n') + 1])
with open(os.path.join(WASH, 'tti_defaults.csv'), 'w', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['file', 'line', 'hook', 'returns', 'tcc', 'apara_overrides', 'body_lines']); w.writerows(tti)

# ---------- 5. per-file reading list ----------
kc = defaultdict(int); lc = defaultdict(int)
for k in knobs: kc[k[0]] += 1
for l in lits: lc[l[0]] += 1
with open(os.path.join(WASH, 'files.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['file', 'lines', 'knobs', 'literals'])
    for p in SCOPE:
        w.writerow([p, TEXT[p].count('\n'), kc[p], lc[p]])

unm = [r for r in rows if r[3] == '?']
print(f'passes {len(rows)}  mapped {len(rows)-len(unm)}  unmapped {len(unm)}')
print(f'files in scope {len(SCOPE)}  lines {sum(TEXT[p].count(chr(10)) for p in SCOPE)}')
print(f'knobs {len(knobs)}  literals {len(lits)}  tti/basicTTI hooks {len(tti)}  '
      f'(APARA overrides {sum(1 for r in tti if r[5]=="yes")})')
for r in unm:
    print('UNMAPPED', r[0], r[1], r[2])
