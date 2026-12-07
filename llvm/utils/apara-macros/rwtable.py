#!/usr/bin/env python3
"""rwtable.py ORIG_RUNS NEW_RUNS [OUT.md] : judge a C->C rewrite on the simulator (2026-12-05).
The t1 PASS label only compares our compiler with gcc on the SAME (rewritten) source, so it cannot see a wrong rewrite.
Outcome here = the rewritten program's return value equals the original's (every set program self-checks against a
structurally different reference and returns nonzero on any mismatch; m.result is NOT a full memory dump, so objects
cannot be compared by name -- tried, gave a false DIFF on a09). acted = m.mcode differs. metric = whole-program ticks."""
import json, os, re, sys, math, filecmp

def words(d):
    m = {}
    for l in open(os.path.join(d, 'm.result')):
        p = l.split()
        if len(p) >= 4 and p[1] == 'mem': m[int(p[2], 16)] = (int(p[3], 16), int(p[4], 16) if len(p) > 4 else -1)
    return m

def objs(d):
    lay = json.load(open(os.path.join(d, 'm.layout.json'))); w = words(d); out = {}
    for name, o in lay.items():
        if name.startswith('__ap'): continue
        out[name] = [w.get(a) for a, *_ in o.get('leaves', [])]
    return out

def status(runs):
    r = {}
    p = os.path.join(runs, 'status.tsv')
    for l in open(p):
        x = l.rstrip('\n').split('\t')
        m = re.search(r'ticks=(\d+)', x[2] if len(x) > 2 else '')
        r[x[0][:-2]] = (x[1], int(m.group(1)) if m else None)
    return r

o_runs, n_runs = sys.argv[1], sys.argv[2]
so, sn = status(o_runs), status(n_runs)
rows = []; cnt = {}
for p in sorted(so):
    if p not in sn: continue
    do, dn = os.path.join(o_runs, p), os.path.join(n_runs, p)
    try:
        ro = json.load(open(os.path.join(do, 'm.result.json')))['return_value']
        rn = json.load(open(os.path.join(dn, 'm.result.json')))['return_value']
        oc = 'SAME' if ro == rn else f'DIFF(ret {ro}->{rn})'
    except Exception as ex:
        oc = f'ERR({type(ex).__name__})'
    acted = not filecmp.cmp(os.path.join(do, 'm.mcode'), os.path.join(dn, 'm.mcode'), shallow=False) \
        if os.path.exists(os.path.join(dn, 'm.mcode')) and os.path.exists(os.path.join(do, 'm.mcode')) else None
    to, tn = so[p][1], sn[p][1]
    ratio = tn / to if to and tn else None
    if not oc.startswith('SAME'): lab = 'BROKE'
    elif not acted: lab = 'NOT_ACTED'
    elif ratio < 0.995: lab = 'ACTED_GAIN'
    elif ratio > 1.005: lab = 'ACTED_LOSS'
    else: lab = 'ACTED_EQUAL'
    cnt[lab] = cnt.get(lab, 0) + 1
    rows.append((p, lab, oc, to, tn, ratio))
L = [f'# rwtable {os.path.basename(o_runs)} -> {os.path.basename(n_runs)}', '', '| program | label | outcome | ticks before | after | ratio |', '|---|---|---|---|---|---|']
for p, lab, oc, to, tn, r in rows:
    L.append(f'| {p} | {lab} | {oc} | {to} | {tn} | {r:.3f} |' if r else f'| {p} | {lab} | {oc} | {to} | {tn} | - |')
ac = [r for *_, r in rows if r and _[0] in ('ACTED_GAIN', 'ACTED_LOSS', 'ACTED_EQUAL')]
gm = math.exp(sum(math.log(x) for x in ac) / len(ac)) if ac else None
L.append(''); L.append(f'counts {cnt}; geomean over acted {gm:.3f}' if gm else f'counts {cnt}')
txt = '\n'.join(L); print(txt)
if len(sys.argv) > 3: open(sys.argv[3], 'w').write(txt + '\n')
