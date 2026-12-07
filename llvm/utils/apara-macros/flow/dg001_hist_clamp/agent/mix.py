#!/usr/bin/env python3
"""kernel2.py RUNDIR SRC.c : kernel ticks / instructions / IPB like opmix.py comp, but macro code counts: a block whose
line map has no line of SRC's own functions (code inlined from apara_c.h shows as ap_xxx:0) takes the kernel status
of the previous block in layout order. Without macros the result equals opmix.py comp."""
import gzip, os, re, sys
sys.path.insert(0, os.path.expanduser('~/complier_hybrid/complier_hybrid_gates/ipb/llvm'))
from slot_attr import bundles
d, src = sys.argv[1], sys.argv[2]; T = open(src).read().split('\n')
lo = next(i for i, l in enumerate(T, 1) if 'KERNEL BEGIN' in l); hi = next(i for i, l in enumerate(T, 1) if 'KERNEL END' in l)
ml = next(i for i, l in enumerate(T, 1) if re.match(r'\s*int\s+main\s*\(', l))
inblk = {}; order = []
for l in open(os.path.join(d, 'lines.txt')):
    p = l.rstrip('\n').split('\t'); order.append(p[0])
    offs = [int(x.split(':')[1].split('.')[0]) for x in p[2:] if x.startswith('main:')]
    other = [x for x in p[2:] if not x.startswith('main:')]
    if offs: inblk[p[0]] = all(lo <= ml + o <= hi for o in offs)
    elif other and all(x.split(':')[0].startswith('ap_') for x in other): inblk[p[0]] = None   # macro code: inherit
B = bundles(os.path.join(d, 'm.aligned.mcode')); lab = {}; cur = None; prev = False; status = {}
for bb in B:
    for x in bb['labels']:
        cur = x; s = inblk.get(x, False if x not in inblk else inblk[x])
        if s is None: s = prev
        status[x] = s; prev = s
    lab[bb['pc']] = cur
cnt = {bb['pc']: sum(1 for i in bb['ins'] if i.strip() and not i.strip().startswith('$null')) for bb in B}
ticks = ins = 0; import collections; MIX=collections.Counter(); kinds={bb['pc']:[i.strip().split()[0] for i in bb['ins'] if i.strip() and not i.strip().startswith('$null')] for bb in B}
with gzip.open(os.path.join(d, 'm.log.gz'), 'rt', errors='replace') as f:
    for l in f:
        if 'McodeInstructionBundle' in l and 'pc=0x' in l:
            pc = int(l.split('pc=0x')[1].split()[0], 16)
            if status.get(lab.get(pc), False):
                ticks += 1; ins += cnt.get(pc, 0)
                for kk in kinds.get(pc,[]): MIX[kk]+=1
print(f'kernel ticks {ticks}  instructions {ins}  IPB {ins/max(ticks,1):.2f}')

print(dict(MIX.most_common()))
