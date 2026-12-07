#!/usr/bin/env python3
"""predict_rules.py C1RUN CANDRUN SRC.c [--real] : estimator stage-1 rules, applied MECHANICALLY (no hand choices).
Uses compile 1's trace + the candidate's static files only (the candidate trace only with --real, after predicting).
  N(line)   = compile-1 executions of a source line = max over compile-1 blocks of runs x dup (all functions)
  min rule  : runs(block) = min over its lines of N(line) / dup(line in this block)
              (covers: outer-vs-inner level, loop test vs body, inlined helper lines, vector body N / VF)
  vector    : a dup > 1 block's runs are rounded down (whole vector steps)
  leftover  : a block whose line also appears with dup F > 1 in another candidate block runs N - floor(N / F) * F
  no lines  : unknown (reported; counted 0)"""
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
                o, r2 = rest.split('.', 1); pp = r2.split('.'); L.append((fs[fn] + int(o), int(pp[1]) if len(pp) > 1 else 1))
        m[p[0]] = L
    return m
def blocks(d):
    B = bundles(os.path.join(d, 'm.aligned.mcode')); lab = {}; cur = None; size = collections.Counter()
    for bb in B:
        for x in bb['labels']: cur = x
        lab[bb['pc']] = cur; size[cur] += 1
    return lab, size
def trace(d, lab):
    ex = collections.Counter()
    with gzip.open(os.path.join(d, 'm.log.gz'), 'rt', errors='replace') as f:
        for l in f:
            if 'McodeInstructionBundle' in l and 'pc=0x' in l: ex[lab.get(int(l.split('pc=0x')[1].split()[0], 16))] += 1
    return ex
l1 = lmap(c1); lab1, s1 = blocks(c1); ex1 = trace(c1, lab1)
N = collections.Counter()
for b in ex1:
    for ln, d in l1.get(b, []): N[ln] = max(N[ln], ex1[b] / s1[b] * d)
l2 = lmap(cand); lab2, s2 = blocks(cand)
vecdup = collections.defaultdict(int)
for b in s2:
    for ln, d in l2.get(b, []):
        if d > 1: vecdup[ln] = max(vecdup[ln], d)
pred = {}
for b in s2:
    L = [(ln, d) for ln, d in l2.get(b, []) if N[ln]]
    if not L: pred[b] = None; continue
    if all(d == 1 for _, d in L) and any(vecdup[ln] > 1 for ln, _ in L):           # leftover of a vector loop
        ln = next(ln for ln, _ in L if vecdup[ln] > 1); F = vecdup[ln]
        pred[b] = N[ln] - (N[ln] // F) * F
        continue
    r = min(N[ln] / d for ln, d in L)
    pred[b] = float(int(r)) if any(d > 1 for _, d in L) else r
tot = sum(s2[b] * (pred[b] or 0) for b in s2)
print(f'PREDICTED ticks: {tot:.0f}  (unknown blocks: {sum(1 for b in s2 if pred[b] is None)}, {sum(s2[b] for b in s2 if pred[b] is None)} bundles)')
if real:
    ex2 = trace(cand, lab2); R = sum(ex2.values())
    print(f'REAL {R}  error {100 * (tot - R) / R:+.1f} %  (real ticks in unknown blocks: {sum(ex2[b] for b in s2 if pred[b] is None)})')
    for b in sorted(s2, key=lambda b: -abs((pred[b] or 0) * s2[b] - ex2[b]))[:8]:
        print(f'  {b:16} {s2[b]:4} pred {pred[b] if pred[b] is not None else "-":>8} real {ex2[b] / s2[b] if s2[b] else 0:8.1f}  {l2.get(b, [])[:4]}')
