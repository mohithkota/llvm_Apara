#!/usr/bin/env python3
"""planner.py -- APARA planner v1 (v0 archived in ~/llvm_src/archive_apara/planner_v0_20261206) (washed: APARA data only, docs/PLANNER_SPEC.md).
  planner.py train TRAINDIR            -> TRAINDIR/table.json (features from compile 1 + families the HAND code used)
  planner.py loo TRAINDIR              -> leave-one-out: predicted families vs the hand code's, per program + totals
  planner.py plan C1DIR SRC.c [TRAINDIR] -> ranked plan (families -> building blocks, top 3 combinations, reasons)
Features (compile 1 only, APARA-measured): kernel instruction mix fractions (opmix comp), diag1 signals, IR counts of
multiplies of widened 8/16-bit values (sum-of-products situations) and narrow loads. Labels: instruction families the
hand-written APARA code executed in its kernel (opmix hand). Model: k nearest hand programs (k = 3, standardised
features) -> probability per family; families map to building blocks; measured block effects (blocks5 / planner5) are
attached as notes. No data from any other processor."""
import sys, os, re, json, math, subprocess, collections
HERE = os.path.dirname(os.path.abspath(__file__)); APM = os.path.expanduser('~/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros')  # fixed path: frozen copies run from the archive
OPMIX = os.path.join(APM, 'flow', 'opmix2.py')   # 2026-12-06 kernel fix (was gates opmix.py: helpers not counted)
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
    r = subprocess.run(['python3', OPMIX, 'comp', os.path.join(c1, 'run'), src], capture_output=True, text=True)
    return mix(r.stdout.split('\n'))

def ir_counts(c1):
    p = os.path.join(c1, 'run', 'm.ll'); t = open(p).read() if os.path.exists(p) else ''
    ext = set(re.findall(r'(%[\w.]+) = (?:sext|zext) (?:<\d+ x )?i(?:8|16)', t))
    muls = re.findall(r'= mul (?:nsw |nuw )*(?:<\d+ x )?i\d+>? (%[\w.]+), (%[\w.]+)', t)
    mulsum = sum(1 for a, b in muls if a in ext or b in ext)
    narrow = len(re.findall(r'= load (?:i8|i16),', t))
    adds = re.findall(r'= (?:add|sub) (?:nsw |nuw )*(?:<\d+ x )?i\d+>? (%[\w.]+), (%[\w.]+)', t)
    addsum = sum(1 for a, b in adds if a in ext or b in ext)
    return {'ir_mul_narrow': mulsum, 'ir_narrow_loads': narrow, 'ir_div': len(re.findall(r'= [su](?:div|rem) ', t)),
            'ir_idiom': len(re.findall(r'@llvm\.(?:ctpop|bitreverse|ctlz|cttz|smax|smin|umax|umin|abs)', t)),
            'ir_add_narrow': addsum,                                  # sums of widened narrow values ($vreduce / lane +)
            'ir_store_narrow': len(re.findall(r'store (?:i8|i16) ', t)),   # narrow results element by element (lane $v)
            'ir_select': len(re.findall(r'= select ', t)) + len(re.findall(r'@llvm\.[su]m(?:ax|in)', t)),
            'ir_bitfield': len(re.findall(r'= (?:lshr|and) ', t))}       # field extraction ($slice)

def sigs(c1):
    p = os.path.join(c1, 'DIAG1.md'); t = open(p).read() if os.path.exists(p) else ''
    if not t:
        r = subprocess.run(['python3', os.path.join(APM, 'diag1.py'), c1], capture_output=True, text=True); t = r.stdout
    return {s: (1 if re.search(r'^\| ' + re.escape(s), t, re.M) else 0) for s in SIGS}

def whole_mix(c1):
    """executed instructions of the WHOLE program by opmix's classes (for programs whose work sits in helpers)"""
    import gzip
    sys.path.insert(0, os.path.expanduser('~/complier_hybrid/complier_hybrid_gates/ipb/llvm'))
    from slot_attr import bundles
    spec = __import__('importlib.util').util.spec_from_file_location('opmix_cls', OPMIX)
    src = open(OPMIX).read(); cls_src = src[src.index('def cls'):src.index('mode = sys.argv[1]')]
    ns = {'re': re}; exec(cls_src, ns); cls = ns['cls']
    run = os.path.join(c1, 'run'); B = bundles(os.path.join(run, 'm.aligned.mcode'))
    mixpc = {bb['pc']: [c for c in map(cls, bb['ins']) if c] for bb in B}
    cnt = collections.Counter()
    with gzip.open(os.path.join(run, 'm.log.gz'), 'rt', errors='replace') as fh:
        for l in fh:
            if 'McodeInstructionBundle' in l and 'pc=0x' in l: cnt.update(mixpc.get(int(l.split('pc=0x')[1].split()[0], 16), []))
    return dict(cnt), sum(cnt.values())

def features(c1, src):
    km, tot = kernel_mix(c1, src); f = {}
    try:
        dyn = int(re.search(r'dyn_instr=(\d+)', open(os.path.join(os.path.dirname(c1.rstrip('/')), os.path.basename(c1.rstrip('/')), '..', os.path.basename(c1.rstrip('/')) + '.line') if False else os.path.join(c1, 'result.txt')).read()).group(1))
    except Exception:
        dyn = None
    if not tot:                                                    # 2026-12-06: kernel fixed (kernel_lines.py); the old '< 30 % of the work -> whole program' fallback re-added setup/check code
        km, tot = whole_mix(c1)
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
    # ISA-meaning rules (APARA instruction semantics, no other processor): situations an instruction does in one step
    e = lambda k: math.expm1(f.get(k, 0))
    rule = {}
    if e('ir_mul_narrow') >= 1: rule['dot'] = 0.6                                   # sum of products of 8/16-bit values
    if e('ir_add_narrow') >= 2 and e('ir_mul_narrow') == 0: rule['vreduce'] = 0.55   # sums of 8/16-bit values
    if e('ir_store_narrow') >= 1 and e('ir_narrow_loads') >= 2: rule['vector_arith'] = 0.55   # narrow elementwise
    if e('ir_narrow_loads') >= 4: rule['wide_load'] = 0.55                          # many narrow reads: words
    if e('ir_bitfield') >= 6 and e('ir_narrow_loads') >= 2: rule['slice'] = 0.5        # field extraction from words
    if e('ir_select') >= 2 or f.get('S-BRANCH', 0): rule['cmov'] = max(rule.get('cmov', 0), 0.5 if e('ir_select') >= 2 else 0.0)
    for k, v in rule.items(): prob[k] = max(prob[k], v)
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

# v1 (2026-12-06): reshapings are real pieces of the combinations, not a side note. Triggers = the DIAG1 per-loop
# signals and their MENU (written before the 10 measured programs), plus loop fusion and full unroll read from the loop
# headers. No other processor's data. Measurement (simulator + check2) picks the winner among the listed candidates.
RESHAPE = {'B3': 'B3 independent copies / chain split / split accumulators', 'B4': 'B4 exact reciprocal (or B5 table)',
           'B5': 'B5 table of the function', 'B8': 'B8 fuse loops over the same range (+ B2 load once)',
           'B10': 'B10 full unroll of fixed small loops'}
SIG2BLK = {'S-BOUND serial': 'B3', 'S-RMW': 'B3', 'S-REDUCE': 'B3', 'S-DIV': 'B4', 'S-SMALLDOM': 'B5'}

def diag_loops(c1):
    p = os.path.join(c1, 'DIAG1.md'); t = open(p).read() if os.path.exists(p) else ''
    out = []
    for sec in re.split(r'^## ', t, flags=re.M)[1:]:
        m = re.match(r'loop line (\d+) `([^`]*)`\s+([\d.]+) %', sec)
        if not m: continue
        out.append({'line': int(m.group(1)), 'code': m.group(2), 'share': float(m.group(3)),
                    'sigs': re.findall(r'^\| (S-[A-Z]+(?: serial| count)?) \|', sec, re.M)})
    return out

def fixed_bound(b_, src):
    """value of a loop bound made only of numbers and #define constants, else None"""
    D = dict(re.findall(r'^\s*#define\s+([A-Za-z_]\w*)\s+\(?\s*(-?\d+)\s*\)?\s*$', open(src).read(), re.M)) if src else {}
    e = re.sub(r'[A-Za-z_]\w*', lambda m: D.get(m.group(0), 'X'), b_)
    if 'X' in e or not re.fullmatch(r'[\d\s+\-*/()]+', e): return None
    try: return int(eval(e, {'__builtins__': {}}))
    except Exception: return None

def reshapes(c1, src=None):
    L, seen = [], set()
    for l in diag_loops(c1):                                       # nested loops on one source line: keep one entry
        if l['share'] >= 10 and l['line'] not in seen: seen.add(l['line']); L.append(l)
    why = {}
    for l in L:
        for s_ in l['sigs']:
            if s_ in SIG2BLK: why.setdefault(SIG2BLK[s_], []).append(f"{s_} at line {l['line']}")
    bound = lambda c: (re.search(r'<=?\s*([^;)]+)[;)]', c) or [None, None])[1]   # for (...; i < B; ...) and while (i < B)
    bs = collections.defaultdict(list)
    for l in L:
        b_ = bound(l['code'])
        if b_: bs[b_.strip()].append(l['line'])
    for b_, ls in bs.items():
        if len(ls) >= 2: why.setdefault('B8', []).append(f'loops at lines {ls} share the range < {b_}')
    for l in L:
        b_ = bound(l['code'])
        v = fixed_bound(b_.strip(), src) if b_ else None
        if v is not None and v <= 64:
            why.setdefault('B10', []).append(f"line {l['line']} has a fixed bound {b_.strip()} = {v}")
    return why

def isa_gate(c1, f, prob):
    """An instruction family is offered only when the program has the work that instruction does (APARA ISA meaning).
    Similar hand programs alone are not enough. Returns the gated probabilities and the reasons for removals."""
    p = os.path.join(c1, 'run', 'm.ll'); t = open(p).read() if os.path.exists(p) else ''
    data = set(re.findall(r'(%[\w.]+) = load ', t))                      # values read from memory
    for _ in range(2):                                                    # + their extends
        data |= {a for a, b in re.findall(r'(%[\w.]+) = (?:sext|zext) \S+ (%[\w.]+)', t) if b in data}
    muls = {m for m, a, b in re.findall(r'(%[\w.]+) = mul (?:nsw |nuw )*(?:<\d+ x )?i\d+>? (%[\w.]+), (%[\w.]+)', t)
            if a in data or b in data}                                    # data x something, not address arithmetic
    adds = re.findall(r'= (?:add|sub) (?:nsw |nuw )*(?:<\d+ x )?i\d+>? (%[\w.]+), (%[\w.]+)', t)
    mul_add = sum(1 for a, b in adds if a in muls or b in muls)          # multiply feeding an add = $dot's work
    e = lambda k: math.expm1(f.get(k, 0)); mx = lambda k: f.get('mix:' + k, 0) > 0
    narrow = e('ir_narrow_loads') >= 1 or f.get('S-NARROW', 0)          # several elements fit in one word
    has = {'dot': mul_add >= 1 or mx('dot (vector multiply-add)'),
           'vreduce': e('ir_add_narrow') >= 1 or mx('vector arith'),
           'vector_arith': narrow, 'wide_load': narrow, 'slice': narrow, 'pack': narrow,
           'cmov': f.get('S-BRANCH', 0) or e('ir_select') >= 1 or mx('select (cmov)'),
           'abs': e('ir_select') >= 1 or e('ir_idiom') >= 1, 'vcast': mx('cast / extend')}
    out, gone = dict(prob), []
    for fam, ok in has.items():
        if fam in out and not ok and out[fam] > 0: gone.append(fam); out[fam] = 0.0
    return out, gone

def plan(c1, src, td, cap=8):
    rows = json.load(open(os.path.join(td, 'table.json')))
    f = features(c1, src); prob, nn = predict(rows, f); prob, gone = isa_gate(c1, f, prob)
    ranked = sorted(prob.items(), key=lambda x: -x[1])
    fams = [fam for fam, p in ranked if p >= 0.5]; why = reshapes(c1, src)
    print(f'# APARA planner v1 plan: {os.path.basename(src)}\n')
    print(f'nearest hand programs (APARA hand code): {", ".join(nn)}\n')
    if gone: print(f'removed (program has no work for them): {", ".join(gone)}\n')
    print('| family | probability | building block |\n|---|---|---|')
    for fam, p in ranked:
        if p > 0: print(f'| {fam} | {p:.2f} | {BLOCKS.get(fam, "-")} |')
    print('\n| reshaping | triggered by (compile-1 signals / loop headers) |\n|---|---|')
    for k, v in why.items(): print(f'| {RESHAPE[k]} | {"; ".join(v)} |')
    # one-of groups: $dot and lane $v do the same work two ways -> separate candidates
    groups = [fams]
    if 'dot' in fams and 'vector_arith' in fams:
        groups = [[x for x in fams if x != 'vector_arith'], [x for x in fams if x != 'dot']]
    rs = [k for k in ['B8', 'B3', 'B4', 'B5'] if k in why]; unr = 'B10' in why
    cands = []
    def add(c):
        if c and c not in cands: cands.append(c)
    for g in groups:
        full = g + rs + (['B10'] if unr else []); add(full)
        if unr: add(g + rs)
    for g in groups:                                               # drop-one: weakest family first, then reshapings
        full = g + rs + (['B10'] if unr else [])
        for x in list(reversed(g)) + rs:
            add([y for y in full if y != x])
    if not cands: cands = [[]]
    name = lambda x: (BLOCKS[x].split(' ')[0] + ' ' + x) if x in BLOCKS else RESHAPE[x].split(' (')[0]
    print(f'\n## candidates to build and measure ({min(len(cands), cap)}; judge: simulator, check2 big-endian; keep the fastest)')
    for i, c in enumerate(cands[:cap], 1):
        print(f'{i}. ' + (' + '.join(name(x) for x in c) if c else 'no APARA family or reshaping triggered: keep the original'))
    print('\nnotes (APARA measurements): pieces can hurt when added (B6 $cmov, word $slice, $dot vs lanes), so every '
          'candidate is measured; apply the pieces to every hot loop.')

if __name__ == '__main__':
    a = sys.argv[1:]
    td = os.path.join(HERE, 'train')
    if a[0] == 'train': train(a[1] if len(a) > 1 else td)
    elif a[0] == 'loo': loo(a[1] if len(a) > 1 else td)
    elif a[0] == 'plan': plan(a[1], a[2], a[3] if len(a) > 3 else td)
