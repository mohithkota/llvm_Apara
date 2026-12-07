#!/usr/bin/env python3
"""predict_bfi.py CANDRUN PROFILE [--real] : estimate from LLVM's own block frequencies (MachineBlockFrequencyInfo,
printed by -print-machine-bfi into CANDRUN/llc.err) of a candidate built WITH compile 1's sample profile + profi.
runs(block) = BFI frequency relative to the function entry x the function's entry count (head samples in PROFILE);
ticks = sum bundles(block) x runs. Machine block BB<N> of function F = label F_bb<N> (BB0 = label F).
The candidate is NOT run for the prediction; --real reads its trace afterwards and compares."""
import sys, os, re, gzip, collections
sys.path.insert(0, os.path.expanduser('~/complier_hybrid/complier_hybrid_gates/ipb/llvm'))
from slot_attr import bundles
d, prof = sys.argv[1], sys.argv[2]; real = '--real' in sys.argv
head = {}
for l in open(prof):
    m = re.match(r'^(\w+):(\d+):(\d+)', l)
    if m: head[m.group(1)] = int(m.group(3))
freq = {}; fn = None
for l in open(os.path.join(d, 'llc.err')):
    m = re.match(r'block-frequency-info: (\w+)', l)
    if m: fn = m.group(1); continue
    m = re.match(r'\s*- BB(\d+)\[[^\]]*\]: float = ([\d.e+]+)', l)
    if m and fn: freq[fn if m.group(1) == '0' else f'{fn}_bb{m.group(1)}'] = (fn, float(m.group(2)))
B = bundles(os.path.join(d, 'm.aligned.mcode')); lab = {}; cur = None; size = collections.Counter()
for bb in B:
    for x in bb['labels']: cur = x
    lab[bb['pc']] = cur; size[cur] += 1
pred = {}
for b in size:
    if b in freq:
        f, fr = freq[b]; pred[b] = fr * head.get(f, 0)
tot = sum(size[b] * pred.get(b, 0) for b in size)
unk = [b for b in size if b not in pred]
print(f'PREDICTED ticks: {tot:.0f}  (blocks without a frequency: {len(unk)}, {sum(size[b] for b in unk)} bundles; functions without an entry count: {sorted(set(f for f, _ in freq.values()) - set(head))})')
if real:
    ex = collections.Counter()
    with gzip.open(os.path.join(d, 'm.log.gz'), 'rt', errors='replace') as fh:
        for l in fh:
            if 'McodeInstructionBundle' in l and 'pc=0x' in l: ex[lab.get(int(l.split('pc=0x')[1].split()[0], 16))] += 1
    R = sum(ex.values())
    print(f'REAL {R}  error {100 * (tot - R) / R:+.1f} %')
    for b in sorted(size, key=lambda b: -abs(size[b] * pred.get(b, 0) - ex[b]))[:5]:
        print(f'  {b:18} {size[b]:4} pred {pred.get(b, "-")!s:>10} real {ex[b] / size[b] if size[b] else 0:9.1f}')
