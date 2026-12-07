#!/usr/bin/env python3
"""kernel2.py RUNDIR SRC.c : kernel ticks / instructions / IPB like opmix.py comp, but macro code counts: a block whose
line map has no line of SRC's own functions (code inlined from apara_c.h shows as ap_xxx:0) takes the kernel status
of the previous block in layout order. Without macros the result equals opmix.py comp."""
import gzip, os, re, sys
sys.path.insert(0, os.path.expanduser('~/complier_hybrid/complier_hybrid_gates/ipb/llvm'))
from slot_attr import bundles
d, src = sys.argv[1], sys.argv[2]; T = open(src).read().split('\n')
# 2026-12-06 kernel fix: block membership from flow/kernel_lines.py (helpers called from the kernel count; WORK mode
# leaves out reference / check / setup code; --markers = old marker-only lines plus called helpers)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from kernel_lines import block_status
inblk, info = block_status(d, src, work='--markers' not in sys.argv)
B = bundles(os.path.join(d, 'm.aligned.mcode')); lab = {}; cur = None; prev = False; status = {}
for bb in B:
    for x in bb['labels']:
        cur = x; s = inblk.get(x, False)
        if s is None: s = prev
        status[x] = s; prev = s
    lab[bb['pc']] = cur
cnt = {bb['pc']: sum(1 for i in bb['ins'] if i.strip() and not i.strip().startswith('$null')) for bb in B}
ticks = ins = 0
with gzip.open(os.path.join(d, 'm.log.gz'), 'rt', errors='replace') as f:
    for l in f:
        if 'McodeInstructionBundle' in l and 'pc=0x' in l:
            pc = int(l.split('pc=0x')[1].split()[0], 16)
            if status.get(lab.get(pc), False): ticks += 1; ins += cnt.get(pc, 0)
print(f'kernel ticks {ticks}  instructions {ins}  IPB {ins/max(ticks,1):.2f}')
