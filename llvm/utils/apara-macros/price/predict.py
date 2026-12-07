#!/usr/bin/env python3
"""predict.py C1RUN CANDRUN SRC.c OUT.tsv : estimate test stage 1 (hand-check helper). Uses ONLY compile 1's trace and
the candidate's STATIC files (m.aligned.mcode, lines.txt) -- the candidate is never run here. Per candidate kernel block:
bundles, source lines (dup), innermost back-edge loop it sits in, and the line-rule run count (compile-1 executions of
its lines / dup). The hand step then corrects blocks whose line rule is wrong (hoisted code, tails) with loop counts.
Writes OUT.tsv; compare later with handcheck.py once the candidate has been run."""
import sys, os, re, gzip, collections
sys.path.insert(0, os.path.expanduser('~/complier_hybrid/complier_hybrid_gates/ipb/llvm'))
from slot_attr import bundles
c1, cand, src, out = sys.argv[1:5]
T = open(src).read().split('\n'); ml = next(i for i, l in enumerate(T, 1) if re.match(r'\s*int\s+main', l))
kb = next(i for i, l in enumerate(T, 1) if 'KERNEL BEGIN' in l); ke = next(i for i, l in enumerate(T, 1) if 'KERNEL END' in l)
def lmap(d):
    m = {}
    for l in open(os.path.join(d, 'lines.txt')):
        p = l.rstrip('\n').split('\t'); L = []
        for x in p[2:]:
            if x.startswith('main:'):
                o, rest = x[5:].split('.', 1); parts = rest.split('.'); L.append((ml + int(o), int(parts[1]) if len(parts) > 1 else 1))
        m[p[0]] = L
    return m
def blocks(d):
    B = bundles(os.path.join(d, 'm.aligned.mcode')); lab = {}; cur = None; size = collections.Counter(); order = []
    for bb in B:
        for x in bb['labels']: cur = x; order.append(x)
        lab[bb['pc']] = cur; size[cur] += 1
    return B, lab, size, order
# compile-1 line executions
l1 = lmap(c1); B1, lab1, s1, _ = blocks(c1); ex = collections.Counter()
with gzip.open(os.path.join(c1, 'm.log.gz'), 'rt', errors='replace') as f:
    for l in f:
        if 'McodeInstructionBundle' in l and 'pc=0x' in l: ex[lab1.get(int(l.split('pc=0x')[1].split()[0], 16))] += 1
line = collections.Counter()
for b in ex:
    if s1[b] and l1.get(b) and all(kb <= ln <= ke for ln, _ in l1[b]):
        for ln, dup in l1[b]: line[ln] = max(line[ln], ex[b] / s1[b] * dup)
# candidate static: blocks, lines, back-edge loops
l2 = lmap(cand); B2, lab2, s2, order = blocks(cand); pos = {b: i for i, b in enumerate(order)}
txt = open(os.path.join(cand, 'm.mcode')).read(); cur = None; back = []
for l in txt.split('\n'):
    m = re.match(r'^(main_bb\d+):', l)
    if m: cur = m.group(1); continue
    g = re.search(r'\$goto (main_bb\d+)', l)
    if g and cur and g.group(1) in pos and cur in pos and pos[g.group(1)] <= pos[cur]: back.append((g.group(1), cur))
kern = [b for b in order if l2.get(b) and all(kb <= ln <= ke for ln, _ in l2[b])]
with open(out, 'w') as f:
    f.write('block\tbundles\tloops(header..latch)\tline_rule_runs\tlines\n')
    for b in kern:
        loops = [f'{h}..{t}' for h, t in back if pos[h] <= pos[b] <= pos[t]]
        pr = [line[ln] / d for ln, d in l2[b] if line[ln]]
        f.write(f"{b}\t{s2[b]}\t{' '.join(loops)}\t{max(pr) if pr else ''}\t{l2[b][:6]}\n")
print('compile-1 kernel line executions:', dict(sorted(line.items())))
print('back-edges (header, latch):', back[:20])
print(open(out).read())
