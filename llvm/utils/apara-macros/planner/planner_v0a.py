#!/usr/bin/env python3
"""planner.py -- APARA planner v0 (washed: APARA data only, docs/PLANNER_SPEC.md).
  planner.py train TRAINDIR            -> TRAINDIR/table.json (features from compile 1 + families the HAND code used)
  planner.py loo TRAINDIR              -> leave-one-out: predicted families vs the hand code's, per program + totals
  planner.py plan C1DIR SRC.c [TRAINDIR] -> ranked plan (families -> building blocks, top 3 combinations, reasons)
Features (compile 1 only, APARA-measured): kernel instruction mix fractions (opmix comp), diag1 signals, IR counts of
multiplies of widened 8/16-bit values (sum-of-products situations) and narrow loads. Labels: instruction families the
hand-written APARA code executed in its kernel (opmix hand). Model: k nearest hand programs (k = 3, standardised
features) -> probability per family; families map to building blocks; measured block effects (blocks5 / planner5) are
attached as notes. No data from any other processor."""
import sys, os, re, json, math, subprocess, collections
HERE = os.path.dirname(os.path.abspath(__file__)); APM = os.path.dirname(HERE)
OPMIX = os.path.expanduser('~/complier_hybrid/complier_hybrid_gates/stepsets/s1_2_2b/defects/opmix.py')
MIXK = ['scalar multiply', 'load scalar', 'store scalar', 'branch', 'divide', 'logic / shift', 'cast / extend',
        'select (cmov)', 'add/sub (incl. address, copy)', 'dot (vector multiply-add)', 'vector arith']
SIGS = ['S-BOUND serial', 'S-BOUND count', 'S-NARROW', 'S-RMW', 'S-DIV', 'S-SMALLDOM', 'S-BRANCH', 'S-REDUCE', 'S-IDIOM']
FAMILIES = {'dot': r'^dot', 'vector_arith': r'^vector arith', 'vreduce': r'\$vreduce', 'pack': r'\$pack',
            'slice': r'\$slice', 'cmov': r'select \(cmov\)', 'wide_load': r'load (wide|vector)', 'abs': r'\$abs',
            'vcast': r'cast.*vector|\$cast \(\$v'}
BLOCKS = {'dot': 'B13 $dot/$accumulate + B1 word windows (+ B2 load once; rearranged copies when read by column = rewrite.py R1c)',
          'vreduce': 'B11 $vreduce on word lanes', 'pack': 'B1 $pack windows across words', 'slice': 'B7 word load + $slice',
          'cmov': 'B6 $cmov instead of branches', 'vector_arith': 'B12 lane $v (+ $replicate)', 'wide_load': 'B1 word / wide loads',
          'abs': 'B14 $abs lanes', 'vcast': 'B15 vector $cast'}

def mix(lines):
    tot = None; out = {}
    for l in lines:
        m = re.match(r'kernel ticks (\d+)\s+instructions (\d+)', l)
        if m: tot = int(m.group(2)); continue
        m = re.match(r'\s+(.*?)\s{2,}(\d+)\s+[\d.]+%', l)
        if m: out[m.group(1).strip()] = int(m.group(2))
    return out, tot

def kernel_mix(c1, src):
    T = open(src).read().split('\n')
    try:
        a = next(i for i, l in enumerate(T, 1) if 'KERNEL BEGIN' in l); b = next(i for i, l in enumerate(T, 1) if 'KERNEL END' in l)
        m = next(i for i, l in enumerate(T, 1) if re.match(r'\s*int\s+main', l))
    except StopIteration:
        return {}, None
    r = subprocess.run(['python3', OPMIX, 'comp', os.path.join(c1, 'run'), str(a), str(b), str(m)], capture_output=True, text=True)
    return mix(r.stdout.split('\n'))

def ir_counts(c1):
    p = os.path.join(c1, 'run', 'm.ll'); t = open(p).read() if os.path.exists(p) else ''
    ext = set(re.findall(r'(%[\w.]+) = (?:sext|zext) (?:<\d+ x )?i(?:8|16)', t))
    muls = re.findall(r'= mul (?:nsw |nuw )*(?:<\d+ x )?i\d+>? (%[\w.]+), (%[\w.]+)', t)
    mulsum = sum(1 for a, b in muls if a in ext or b in ext)
    narrow = len(re.findall(r'= load (?:i8|i16),', t))
    return {'ir_mul_narrow': mulsum, 'ir_narrow_loads': narrow, 'ir_div': len(re.findall(r'= [su](?:div|rem) ', t)),
            'ir_idiom': len(re.findall(r'@llvm\.(?:ctpop|bitreverse|ctlz|cttz|smax|smin|umax|umin|abs)', t))}

def sigs(c1):
    p = os.path.join(c1, 'DIAG1.md'); t = open(p).read() if os.path.exists(p) else ''
    if not t:
        r = subprocess.run(['python3', os.path.join(APM, 'diag1.py'), c1], capture_output=True, text=True); t = r.stdout
    return {s: (1 if re.search(r'^\| ' + re.escape(s), t, re.M) else 0) for s in SIGS}

def features(c1, src):
    km, tot = kernel_mix(c1, src); f = {}
    for k in MIXK: f['mix:' + k] = (km.get(k, 0) / tot) if tot else 0.0
    f.update(sigs(c1)); f.update({k: math.log1p(v) for k, v in ir_counts(c1).items()})
    return f

def families(hand_mix_file):
    km, tot = mix(open(hand_mix_file).read().split('\n'))
    return {fam: int(any(re.search(rx, k) and v > 0 for k, v in km.items())) for fam, rx in FAMILIES.items()}

def train(td):
    rows = []
    for p in sorted(os.listdir(td)):
        W = os.path.join(td, p)
        if not os.path.isdir(W) or not os.path.exists(os.path.join(W, 'hand_mix.txt')): continue
        src = os.path.join(W, 'c1', 'src', p + '.c')
        if not os.path.exists(src): continue
        rows.append({'prog': p, 'f': features(os.path.join(W, 'c1'), src), 'y': families(os.path.join(W, 'hand_mix.txt'))})
    json.dump(rows, open(os.path.join(td, 'table.json'), 'w'), indent=1)
    print(len(rows), 'training programs ->', os.path.join(td, 'table.json'))

def predict(rows, f, k=3, skip=None):
    keys = sorted(rows[0]['f'])
    R = [r for r in rows if r['prog'] != skip]
    mu = {x: sum(r['f'][x] for r in R) / len(R) for x in keys}
    sd = {x: (sum((r['f'][x] - mu[x]) ** 2 for r in R) / len(R)) ** 0.5 or 1.0 for x in keys}
    z = lambda g: [(g.get(x, 0) - mu[x]) / sd[x] for x in keys]
    q = z(f); dist = sorted(((sum((a - b) ** 2 for a, b in zip(q, z(r['f']))) ** 0.5, r) for r in R), key=lambda x: x[0])[:k]
    w = [1 / (d + 1e-6) for d, _ in dist]
    prob = {fam: sum(wi * r['y'][fam] for wi, (_, r) in zip(w, dist)) / sum(w) for fam in FAMILIES}
    return prob, [r['prog'] for _, r in dist]

def loo(td):
    rows = json.load(open(os.path.join(td, 'table.json')))
    tp = fp = fn = 0; per = collections.Counter()
    for r in rows:
        prob, nn = predict(rows, r['f'], skip=r['prog'])
        pred = {f for f, p in prob.items() if p >= 0.5}; true = {f for f, v in r['y'].items() if v}
        tp += len(pred & true); fp += len(pred - true); fn += len(true - pred)
        for f in FAMILIES:
            per[(f, f in pred, f in true)] += 1
        print(f"{r['prog']:26} predicted {sorted(pred)}  hand {sorted(true)}  (neighbours {nn})")
    P = tp / max(tp + fp, 1); Rc = tp / max(tp + fn, 1)
    print(f'\nLEAVE-ONE-OUT over {len(rows)} hand programs: precision {P:.2f}  recall {Rc:.2f}  (tp {tp}, fp {fp}, fn {fn})')
    for f in FAMILIES:
        a, b, c = per[(f, True, True)], per[(f, True, False)], per[(f, False, True)]
        if a + b + c: print(f'  {f:13} hit {a}  false alarm {b}  missed {c}')

def plan(c1, src, td):
    rows = json.load(open(os.path.join(td, 'table.json')))
    f = features(c1, src); prob, nn = predict(rows, f)
    ranked = sorted(prob.items(), key=lambda x: -x[1])
    sure = [fam for fam, p in ranked if p >= 0.5]; maybe = [fam for fam, p in ranked if 0.25 <= p < 0.5]
    print(f'# APARA planner v0 plan: {os.path.basename(src)}\n')
    print(f'nearest hand programs (APARA hand code): {", ".join(nn)}\n')
    print('| family | probability | building block |\n|---|---|---|')
    for fam, p in ranked:
        if p > 0: print(f'| {fam} | {p:.2f} | {BLOCKS.get(fam, "-")} |')
    tops = [sure, sure + maybe[:1], [x for x in sure if x != (sure[-1] if sure else None)] if len(sure) > 1 else sure + maybe[1:2]]
    print('\n## top 3 combinations to build and measure (judge: simulator, check2 big-endian)')
    seen = set()
    for i, t in enumerate(tops, 1):
        key = tuple(sorted(t))
        if key in seen: continue
        seen.add(key)
        print(f'{i}. ' + (' + '.join(BLOCKS[x].split(' ')[0] + ' ' + x for x in t) if t else 'no APARA family predicted: keep the original'))
    print('\nalways also consider (restructurings, measured on APARA in blocks5 / planner5): B2 load once when windows are re-read; '
          'B4 exact reciprocal for loop-invariant divides (small, never hurt); B10 full unroll of small fixed loops '
          '(helps when it makes masks constant; unroll_count 4 hurt m048); B6 can hurt alone (g004, g018).')

if __name__ == '__main__':
    a = sys.argv[1:]
    td = os.path.join(HERE, 'train')
    if a[0] == 'train': train(a[1] if len(a) > 1 else td)
    elif a[0] == 'loo': loo(a[1] if len(a) > 1 else td)
    elif a[0] == 'plan': plan(a[1], a[2], a[3] if len(a) > 3 else td)
