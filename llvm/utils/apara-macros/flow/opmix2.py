#!/usr/bin/env python3
"""opmix.py hand LOG ALIGNED | opmix.py comp RUNDIR FIRST LAST MAINLINE : executed kernel instructions by class."""
import gzip, os, re, sys, collections
sys.path.insert(0, os.path.expanduser('~/complier_hybrid/complier_hybrid_gates/ipb/llvm'))
from slot_attr import bundles
def cls(i):
    s = i.strip(); t = s.split()
    if not t or t[0] == '$null': return None
    op = t[0]
    if op.startswith('$dot'): return 'dot (vector multiply-add)'
    if op == '$v': return 'vector arith'
    if op in ('$ld', '$st'):
        ty = re.search(r'\((\$?[uiv]\w+)\)', s); ty = ty.group(1) if ty else '?'
        spill = re.search(r'\[\$r26 \+ -', s)
        kind = 'spill ' if spill else ''
        wide = 'wide/vector ' if ('256' in ty or ty.startswith('$v') or '128' in ty) else 'scalar '
        return f'{kind}{"load" if op == "$ld" else "store"} {wide.strip()}'
    if op == '?': return 'branch'
    if op == '$cmov': return 'select (cmov)'
    if op == '$cast': return 'cast / extend'
    if op == '$set': return 'constant set'
    if op == '*': return 'scalar multiply'
    if op in ('+', '-'):
        return 'add/sub (incl. address, copy)'
    if op in ('&', '|', '^', '>>', '<<', '~'): return 'logic / shift'
    if op == '/': return 'divide'
    return 'other ' + op
mode = sys.argv[1]
if mode == 'hand':
    log, al = sys.argv[2], sys.argv[3]; txt = open(al).read()
    b = int(re.search(r'^KERNEL_BEGIN: // pc=0x([0-9a-f]+)', txt, re.M).group(1), 16)
    e = int(re.search(r'^KERNEL_END: // pc=0x([0-9a-f]+)', txt, re.M).group(1), 16)
    B = bundles(al); inK = lambda pc: b <= pc < e
else:
    # 2026-12-06 copy of gates opmix.py with the kernel fix: `comp RUNDIR SRC.c [--markers]` (flow/kernel_lines.py:
    # helpers called from the kernel count; WORK mode leaves out reference / check / setup code)
    d, src = sys.argv[2], sys.argv[3]
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from kernel_lines import block_status
    log, al = os.path.join(d, 'm.log.gz'), os.path.join(d, 'm.aligned.mcode')
    st, info = block_status(d, src, work='--markers' not in sys.argv)
    B = bundles(al); lab = {}; cur = None; inblk = {}; prev = False
    for bb in B:
        for x in bb['labels']:
            cur = x; s_ = st.get(x, False)
            if s_ is None: s_ = prev
            inblk[x] = s_; prev = s_
        lab[bb['pc']] = cur
    inK = lambda pc: inblk.get(lab.get(pc), False)
mix = {bb['pc']: [c for c in map(cls, bb['ins']) if c] for bb in B}
cnt = collections.Counter(); ticks = 0
with gzip.open(log, 'rt', errors='replace') as f:
    for l in f:
        if 'McodeInstructionBundle' in l and 'pc=0x' in l:
            pc = int(l.split('pc=0x')[1].split()[0], 16)
            if inK(pc):
                ticks += 1; cnt.update(mix.get(pc, []))
tot = sum(cnt.values())
print(f'kernel ticks {ticks}  instructions {tot}  IPB {tot/max(ticks,1):.2f}')
for k, v in cnt.most_common(): print(f'  {k:32} {v:8}  {100*v/max(tot,1):5.1f}%')
