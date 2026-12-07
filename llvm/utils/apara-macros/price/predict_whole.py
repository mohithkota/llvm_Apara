#!/usr/bin/env python3
"""predict_whole.py C1RUN CANDRUN SRC.c [--real] : estimate test on the WHOLE program (every function). Line map keys
"fn:offset.base.dup" -> source line = fn's definition line + offset. Prediction uses ONLY compile 1's trace and the
candidate's static files; --real additionally reads the candidate's trace and prints the comparison (run it only AFTER
the prediction was written)."""
import sys, os, re, gzip, collections
sys.path.insert(0, os.path.expanduser('~/complier_hybrid/complier_hybrid_gates/ipb/llvm'))
from slot_attr import bundles
c1, cand, src = sys.argv[1:4]; real = '--real' in sys.argv
fs = {}
for n, l in enumerate(open(src), 1):
    m = re.match(r'^[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\([^;]*$', l)
    if m and m.group(1) not in ('if', 'for', 'while', 'switch', 'return'): fs.setdefault(m.group(1), n)
def lmap(d):
    m = {}
    for l in open(os.path.join(d, 'lines.txt')):
        p = l.rstrip('\n').split('\t'); L = []
        for x in p[2:]:
            x = x.split('@')[0]; fn, rest = x.split(':', 1)
            if fn in fs:
                o, r2 = rest.split('.', 1); parts = r2.split('.'); L.append((fs[fn] + int(o), int(parts[1]) if len(parts) > 1 else 1))
        m[p[0]] = L
    return m
def blocks(d):
    B = bundles(os.path.join(d, 'm.aligned.mcode')); lab = {}; cur = None; size = collections.Counter()
    for bb in B:
        for x in bb['labels']: cur = x
        lab[bb['pc']] = cur; size[cur] += 1
    return lab, size
def runs(d, lab, size):
    ex = collections.Counter()
    with gzip.open(os.path.join(d, 'm.log.gz'), 'rt', errors='replace') as f:
        for l in f:
            if 'McodeInstructionBundle' in l and 'pc=0x' in l: ex[lab.get(int(l.split('pc=0x')[1].split()[0], 16))] += 1
    return ex
l1 = lmap(c1); lab1, s1 = blocks(c1); ex1 = runs(c1, lab1, s1)
line = collections.Counter()
for b in ex1:
    if s1[b] and l1.get(b):
        for ln, dup in l1[b]: line[ln] = max(line[ln], ex1[b] / s1[b] * dup)
l2 = lmap(cand); lab2, s2 = blocks(cand)
pred = {}
for b in s2:
    pr = [line[ln] / d for ln, d in l2.get(b, []) if line[ln]]
    pred[b] = max(pr) if pr else None
tot = sum(s2[b] * (pred[b] or 0) for b in s2); unk = sum(s2[b] for b in s2 if pred[b] is None)
print(f'PREDICTED whole-program ticks (line rule): {tot:.0f}; blocks without a prediction: {sum(1 for b in s2 if pred[b] is None)} ({unk} bundles)')
if real:
    ex2 = runs(cand, lab2, s2); R = sum(ex2.values())
    print(f'REAL {R}; error {100 * (tot - R) / R:+.1f} %; ticks in unpredicted blocks {sum(ex2[b] for b in s2 if pred[b] is None)}')
    print('largest misses (block, bundles, predicted runs, real runs, lines):')
    for b in sorted(s2, key=lambda b: -abs((pred[b] or 0) * s2[b] - ex2[b]))[:10]:
        print(f'  {b:16} {s2[b]:4} {pred[b] if pred[b] is not None else "-":>8} {ex2[b] / s2[b] if s2[b] else 0:8.1f}  {l2.get(b, [])[:4]}')
