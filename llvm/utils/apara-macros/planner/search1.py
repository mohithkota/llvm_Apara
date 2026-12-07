#!/usr/bin/env python3
"""search1.py -- planner v2 layer-1 search (2026-12-06): drive the compiler's OWN plan passes, measure, keep the best.

  search1.py SRC.c OUTDIR [-j N]
1. compile 1 (flow/compile.sh: production flags + line-map chains + loop-cost report)  -> OUTDIR/c1
2. planner2 facts: hottest kernel loop, its limit (instructions / memory / divides / chain), measured-vs-model gap,
   pressure, what it already executes
3. variants = existing mechanisms that attack that limit (no hand-written code, no per-program list):
     chain or gap   -> -apara-unroll-plan (full unroll under the IMEM budget), accum-plan k cap 4 / 2
     spills         -> accum-plan k cap 2 / 1 (fewer independent copies, fewer live values)
     multi-block    -> -apara-pad-copy (padded copy removes border tests)
     $dot work      -> -apara-ml-dot
4. judge: every variant compiled + simulated; check2 vs compile 1 (big-endian reference); kernel ticks from the fixed
   kernel tool; keep the fastest CORRECT, else compile 1. Results in OUTDIR/SEARCH.md.
"""
import os, re, subprocess, sys, json
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); APM = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import planner2 as P2

def sh(cmd, log):
    with open(log, 'w') as f: return subprocess.run(cmd, shell=True, stdout=f, stderr=subprocess.STDOUT).returncode

def kticks(o):
    t = open(os.path.join(o, 'kernel.txt')).read() if os.path.exists(os.path.join(o, 'kernel.txt')) else ''
    m = re.search(r'kernel ticks (\d+)', t); return int(m.group(1)) if m else None

def build(src, o, x=''):
    if not os.path.exists(os.path.join(o, 'kernel.txt')):
        sh(f'XFLAGS="{x}" timeout 1500 bash {APM}/flow/compile.sh {src} {o}', o + '.log')
    return kticks(o)

def facts(c1):
    """hot-loop diagnosis from planner2's mechanisms (same code paths as `planner2.py plan`)"""
    import planner as P1
    run = os.path.join(c1, 'run'); src = next(os.path.join(c1, 'src', f) for f in os.listdir(os.path.join(c1, 'src')) if f.endswith('.c'))
    st, info = P2.block_status(run, src); ticks, heads = P2.label_ticks(run)
    f = P1.features(c1, src); fams_p, _ = P1.predict(json.load(open(os.path.join(HERE, 'train', 'table.json'))), f)
    gated, _ = P1.isa_gate(c1, f, {k: 1.0 for k in fams_p}); fams = {k: v > 0 for k, v in gated.items()}
    best = None
    for lp in P2.loop_facts(run):
        if not any(st.get(x) for x in lp['labels']): continue
        t = sum(ticks.get(x, 0) for x in lp['labels']); it = heads.get(lp['head'], 0)
        if t and it and (best is None or t > best['ticks']): best = dict(lp, ticks=t, iters=it, per=t / it)
    return best, fams

def variants(lp, fams):
    v = []
    if lp is None: return v
    b, lim = P2.diagnose(lp); gap = lp['per'] - max(b.values())
    if lim == 'chain' or gap > 0.5 * max(b.values()):
        v += [('unroll-plan', '-mllvm -apara-unroll-plan'), ('accum-k4', '-mllvm -apara-accum-plan-max=4'),
              ('accum-k2', '-mllvm -apara-accum-plan-max=2')]
    if lp['pressure'] > P2.REGS:
        v += [('accum-k2', '-mllvm -apara-accum-plan-max=2'), ('accum-k1', '-mllvm -apara-accum-plan-max=1')]
    if lp['blocks'] > 1: v.append(('pad-copy', '-mllvm -apara-pad-copy'))
    if fams.get('dot'): v.append(('ml-dot', '-mllvm -apara-ml-dot'))
    seen, out = set(), []
    for n, x in v:
        if n not in seen: seen.add(n); out.append((n, x))
    return out

def main():
    a = sys.argv[1:]; src, out = os.path.abspath(a[0]), os.path.abspath(a[1]); j = int(a[a.index('-j') + 1]) if '-j' in a else 2
    os.makedirs(out, exist_ok=True); c1 = os.path.join(out, 'c1')
    k1 = build(src, c1)
    lp, fams = facts(c1); V = variants(lp, fams)
    with ThreadPoolExecutor(j) as ex:
        res = list(ex.map(lambda nx: (nx[0], nx[1], build(src, os.path.join(out, 'v_' + nx[0]), nx[1])), V))
    rows = []
    for n, x, k in res:
        o = os.path.join(out, 'v_' + n)
        chk = subprocess.run(['python3', f'{APM}/flow/check2.py', c1, o], capture_output=True, text=True).stdout
        ok = 'CORRECT' in chk.split('\n')[-2] if chk.strip() else False
        ok = ok or ('VERDICT: CORRECT' in chk)
        rows.append((n, x, k, ok))
    good = [r for r in rows if r[3] and r[2]]
    best = min(good, key=lambda r: r[2]) if good else None
    if best and k1 and best[2] >= k1: best = None
    L = [f'# search1: {os.path.basename(src)}', '',
         f"hot loop: {lp['header'] if lp else '-'}  limit: {P2.diagnose(lp)[1] if lp else '-'}  ticks/iter {lp['per']:.1f}  "
         f"pressure {lp['pressure'] if lp else '-'}" if lp else 'no hot kernel loop', '',
         '| variant | flags | kernel ticks | vs compile 1 | correct |', '|---|---|---|---|---|',
         f'| compile 1 | production | {k1} | x1.000 | reference |']
    for n, x, k, ok in rows:
        L.append(f"| {n} | `{x}` | {k} | {('x%.3f' % (k / k1)) if k and k1 else '-'} | {'yes' if ok else 'NO'} |")
    L += ['', f"KEEP: {best[0] + ' (' + best[1] + ')' if best else 'compile 1'}"]
    open(os.path.join(out, 'SEARCH.md'), 'w').write('\n'.join(L) + '\n'); print('\n'.join(L))

if __name__ == '__main__':
    main()
