# hand check: predict a candidate's block run counts from compile 1's profile (line counts) and the candidate's
# static line map (duplication factors); compare with the candidate's real trace. Kernel blocks only.
import sys, os, gzip, re, collections
sys.path.insert(0, os.path.expanduser('~/complier_hybrid/complier_hybrid_gates/ipb/llvm'))
from slot_attr import bundles
def load(d, src):
    T = open(src).read().split('\n'); ml = next(i for i, l in enumerate(T, 1) if re.match(r'\s*int\s+main', l))
    kb = next(i for i, l in enumerate(T, 1) if 'KERNEL BEGIN' in l); ke = next(i for i, l in enumerate(T, 1) if 'KERNEL END' in l)
    locs = {}
    for l in open(os.path.join(d, 'lines.txt')):
        p = l.rstrip('\n').split('\t'); L = []
        for x in p[2:]:
            if x.startswith('main:'):
                o, rest = x[5:].split('.', 1); parts = rest.split('.'); dup = int(parts[1]) if len(parts) > 1 else 1
                L.append((ml + int(o), dup))
        locs[p[0]] = L
    B = bundles(os.path.join(d, 'm.aligned.mcode')); lab = {}; cur = None; size = collections.Counter()
    for bb in B:
        for x in bb['labels']: cur = x
        lab[bb['pc']] = cur; size[cur] += 1
    ex = collections.Counter()
    with gzip.open(os.path.join(d, 'm.log.gz'), 'rt', errors='replace') as f:
        for l in f:
            if 'McodeInstructionBundle' in l and 'pc=0x' in l: ex[lab.get(int(l.split('pc=0x')[1].split()[0], 16))] += 1
    runs = {b: ex[b] / size[b] for b in ex if size[b]}
    kern = {b for b in runs if locs.get(b) and all(kb <= ln <= ke for ln, _ in locs[b])}
    return locs, runs, size, kern
d1, d2, src = sys.argv[1], sys.argv[2], sys.argv[3]
l1, r1, s1, k1 = load(d1, src); l2, r2, s2, k2 = load(d2, src)
line = collections.Counter()                       # compile-1 executions per C line = max(block runs x dup)
for b in k1:
    for ln, dup in l1[b]: line[ln] = max(line[ln], r1[b] * dup)
print('compile-1 executions per kernel line:', dict(sorted(line.items())))
tot_p = tot_r = 0
print(f"{'block':12} {'bundles':>7} {'pred runs':>9} {'real runs':>9}  lines(dup)")
for b in sorted(k2, key=lambda b: -r2[b] * s2[b]):
    preds = [line[ln] / dup for ln, dup in l2[b] if line[ln]]
    pr = max(preds) if preds else None          # a block runs as often as its most-executed line / its copies
    tot_r += r2[b] * s2[b]; tot_p += (pr or 0) * s2[b]
    print(f"{b:12} {s2[b]:7} {pr if pr is not None else '-':>9} {r2[b]:9.0f}  {l2[b][:6]}")
print(f'kernel ticks: predicted {tot_p:.0f}  real {tot_r:.0f}  error {100 * (tot_p - tot_r) / tot_r:+.1f} %')
