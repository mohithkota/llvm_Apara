#!/usr/bin/env python3
"""bench_ops.py OUTDIR : P1b -- for every IR operation x integer type (scalar + vector shapes) three numbers:
  TTI   : the cost LLVM's APARA price list gives the operation (opt -passes='print<cost-model>', recip-throughput) --
          what the loop vectorizer / SLP / unroller see
  EMIT  : APARA instructions our back end really emits for it (llc -O2, sequential mcode, minus a baseline function
          that only loads + stores the same types)
  IDEAL : APARA instructions the ISA needs, ONLY where it follows directly from the ISA instruction list
          (isa/isa_spec.json); otherwise empty ("to decide")
Every function loads its inputs from pointers and stores its result, so the operation cannot be folded away.
Integer only (owner rule). Output: OUTDIR/ops.tsv + OUTDIR/ops.ll (input) + OUTDIR/ops.mcode + OUTDIR/cost.txt."""
import os, re, subprocess, sys
B = os.path.expanduser('~/llvm_src/build/bin')
XF = os.environ.get('BENCH_FLAGS', '').split()   # extra flags for opt AND llc (e.g. -apara-vreduce)

SC = ['i8', 'i16', 'i32', 'i64']
VEC = ['<8 x i8>', '<4 x i16>', '<2 x i32>',                 # one 64-bit register (legal on APARA)
       '<16 x i8>', '<8 x i16>', '<4 x i32>', '<2 x i64>']    # two registers (split by LLVM)
def nm(t): return t.replace('<', 'v').replace(' x ', 'x').replace('>', '')
def bits(t):
    m = re.match(r'<(\d+) x i(\d+)>', t)
    return int(m[1]) * int(m[2]) if m else int(t[1:])
def elem(t):
    m = re.match(r'<(\d+) x (i\d+)>', t); return (int(m[1]), m[2]) if m else (1, t)
def lanes_tag(t):                                             # APARA lane type of a 64-bit vector
    n, e = elem(t); return {'i8': 'vi8', 'i16': 'vi16', 'i32': 'vi32'}.get(e) if bits(t) == 64 else None

OPS = []   # (name, in-types, out-type, body lines using %a %b, ideal count or None, ideal note)
def op(name, tin, tout, body, ideal=None, note=''): OPS.append((name, tin, tout, body, ideal, note))

for t in SC + VEC:
    v = t.startswith('<'); one = bits(t) == 64 or not v
    regs = max(1, bits(t) // 64)
    for o in ['add', 'sub', 'mul', 'and', 'or', 'xor', 'shl', 'lshr', 'ashr']:
        ideal = regs if (not v or lanes_tag(t) or bits(t) == 128) and not (v and o in ('shl', 'lshr', 'ashr')) else None
        note = '' if ideal is None else ('$v ' if v else '') + o + f' x{regs}'
        if v and o in ('and', 'or', 'xor'): ideal, note = regs, f'scalar {o} on the whole word x{regs}'
        op(f'{o}_{nm(t)}', [t, t], t, [f'%r = {o} {t} %a, %b'], ideal, note)
    for o in ['sdiv', 'udiv']:
        if not v: op(f'{o}_{nm(t)}', [t, t], t, [f'%r = {o} {t} %a, %b'], 1, '/ (one divide)')
    if not v:
        op(f'select_slt_{nm(t)}', [t, t], t, [f'%c = icmp slt {t} %a, %b', f'%r = select i1 %c, {t} %a, {t} %b'], 2,
           '- then $cmov (compare vs 0); i64: overflow care')
    for f in ['smax', 'smin', 'umax', 'umin']:
        op(f'{f}_{nm(t)}', [t, t], t, [f'%r = call {t} @llvm.{f}.{"v" + str(elem(t)[0]) + elem(t)[1] if v else t}({t} %a, {t} %b)'],
           2 if not v else None, '- then $cmov' if not v else 'no lane max/min instruction in the ISA list')
    op(f'abs_{nm(t)}', [t], t, [f'%r = call {t} @llvm.abs.{"v" + str(elem(t)[0]) + elem(t)[1] if v else t}({t} %a, i1 false)'],
       regs if (v and (lanes_tag(t) or bits(t) == 128)) else (2 if not v else None),
       '$abs per lane' if v else 'neg + $cmov (scalar signed $abs is wrong: PLAN item 2)')
    if not v:
        for f in ['ctpop', 'ctlz', 'cttz', 'bitreverse']:
            extra = ', i1 false' if f in ('ctlz', 'cttz') else ''
            op(f'{f}_{nm(t)}', [t], t, [f'%r = call {t} @llvm.{f}.{t}({t} %a{extra})'], None, 'built from several instructions')
# reductions of one register / two registers
for t in VEC:
    n, e = elem(t); regs = bits(t) // 64; lt = lanes_tag(t)
    for f in ['add', 'smax', 'smin', 'umax', 'umin', 'or', 'and', 'xor']:
        ideal = None; note = ''
        if f == 'add' and lt: ideal, note = 1, f'$vreduce + ({lt})'
        elif f == 'add' and regs == 2: ideal, note = 2, '$v + of the 2 halves, then $vreduce +'
        elif f in ('smax', 'smin') and lt: note = '$vreduce $max/$min exists -- held: correctness questioned (old study ISA_VECTOR_REFERENCE section 12)'
        op(f'reduce_{f}_{nm(t)}', [t], e, [f'%r = call {e} @llvm.vector.reduce.{f}.v{n}{e}({t} %a)'], ideal, note)
# multiply-add reductions (the $dot shape) and widening
for (t, w, n) in [('<8 x i8>', 'i32', 8), ('<4 x i16>', 'i32', 4), ('<16 x i8>', 'i32', 16), ('<8 x i16>', 'i32', 8)]:
    e = elem(t)[1]; vw = f'<{n} x {w}>'; regs = bits(t) // 64
    for s in ['sext', 'zext']:
        op(f'dotred_{s}_{nm(t)}', [t, t], w, [f'%xa = {s} {t} %a to {vw}', f'%xb = {s} {t} %b to {vw}', f'%m = mul {vw} %xa, %xb',
                                              f'%r = call {w} @llvm.vector.reduce.add.v{n}{w}({vw} %m)'],
           regs, f'$dot ({"v" + ("i" if s == "sext" else "u") + e[1:]}) x{regs} (+ $accumulate)')
for (src, dst) in [('<8 x i8>', '<8 x i16>'), ('<4 x i16>', '<4 x i32>'), ('<2 x i32>', '<2 x i64>'), ('<8 x i8>', '<8 x i32>')]:
    for s in ['sext', 'zext']:
        ideal = 1 if bits(dst) == 2 * bits(src) else None
        op(f'{s}_{nm(src)}_to_{nm(dst)}', [src], dst, [f'%r = {s} {src} %a to {dst}'], ideal,
           'vector $cast widen (pair result)' if ideal else 'two steps')
    op(f'trunc_{nm(dst)}_to_{nm(src)}', [dst], src, [f'%r = trunc {dst} %a to {src}'], 1 if bits(dst) == 2 * bits(src) else None,
       'vector $cast narrow (pair input)')
for (a, b) in [('i8', 'i32'), ('i16', 'i32'), ('i32', 'i64'), ('i8', 'i64')]:
    for s in ['sext', 'zext']: op(f'{s}_{a}_to_{b}', [a], b, [f'%r = {s} {a} %a to {b}'], 1, '$cast (often folded into the load)')
    op(f'trunc_{b}_to_{a}', [b], a, [f'%r = trunc {b} %a to {a}'], 1, '$cast (often folded into the store)')
# lane access / build
for t in ['<8 x i8>', '<4 x i16>', '<2 x i32>']:
    n, e = elem(t)
    op(f'extract_c1_{nm(t)}', [t], e, [f'%r = extractelement {t} %a, i32 1'], 1, '$slice')
    op(f'insert_c1_{nm(t)}', [t, e], t, [f'%r = insertelement {t} %a, {e} %b, i32 1'], None, 'and-mask + shift + or, or $pack (to decide)')
    op(f'splat_{nm(t)}', [e], t, [f'%i = insertelement {t} poison, {e} %a, i32 0',
                                  f'%r = shufflevector {t} %i, {t} poison, <{n} x i32> zeroinitializer'], None, 'to decide ($replicate only inside $v)')
    # P1b-2c fix: N DISTINCT inputs (the first version alternated 2 values and the back end exploited the repetition:
    # 10 instead of the real cost -> the price table under-priced gathers -> h010 2.4x slower)
    op(f'build_{nm(t)}', [e] * n, t, [f'%i0 = insertelement {t} poison, {e} %v0, i32 0'] +
       [f'%i{k} = insertelement {t} %i{k-1}, {e} %v{k}, i32 {k}' for k in range(1, n)] + [f'%r = add {t} %i{n-1}, zeroinitializer'],
       None, '$pack 64/32 for 2 x i32; narrower: to decide')
# memory
for t in SC + ['<8 x i8>', '<4 x i16>', '<2 x i32>', '<16 x i8>', '<4 x i32>']:
    op(f'load_{nm(t)}', [t], t, ['%r = add ' + t + ' %a, ' + ('zeroinitializer' if t.startswith('<') else '0')], None, 'baseline-equal (load/store cost)')

def fn(name, tin, tout, body, base=False):
    al = lambda t: 16 if bits(t) >= 128 else 8
    args = ', '.join(f'ptr %p{i}' for i in range(len(tin))) + ', ptr %po'
    L = [f'define void @f_{name}({args}) {{']
    vn = any('%v0' in b for b in body) or len(tin) > 2   # build bodies use %v0..%vN, every other body %a / %b
    for i, t in enumerate(tin):
        L.append(f'  %{"v" + str(i) if vn else "ab"[i]} = load volatile {t}, ptr %p{i}, align {al(t)}')
    if base: L.append(f'  store volatile {tin[0]} {"%v0" if vn else "%a"}, ptr %po, align {al(tin[0])}')
    else:
        L += ['  ' + x for x in body]; L.append(f'  store volatile {tout} %r, ptr %po, align {al(tout)}')
    L += ['  ret void', '}']
    return '\n'.join(L)

def count_mcode(txt):
    cnt = {}; cur = None
    for line in txt.split('\n'):
        m = re.match(r'^(f_\w+?)(_bb\d+)?:', line)
        if m: cur = m.group(1) if not m.group(2) or cur is None else cur; cnt.setdefault(cur, 0); continue
        if re.match(r'^\w+:', line): cur = None; continue
        s = line.strip()
        if cur and s and s not in ('||', ';') and not s.startswith(('$null', '//', '.')): cnt[cur] += 1
    return cnt

def main():
    out = sys.argv[1]; os.makedirs(out, exist_ok=True)
    fns = []
    basetypes = sorted({tuple(o[1]) for o in OPS} | {(o[2],) for o in OPS})
    for o in OPS: fns.append(fn(*o[:4]))
    for bt in basetypes: fns.append(fn('BASE_' + '_'.join(nm(t) for t in bt), list(bt), bt[0], [], base=True))
    ll = os.path.join(out, 'ops.ll'); open(ll, 'w').write('target triple = "apara"\n\n' + '\n\n'.join(fns) + '\n')
    c = subprocess.run([f'{B}/opt', '-passes=print<cost-model>', '-disable-output', ll] + XF, capture_output=True, text=True)
    open(os.path.join(out, 'cost.txt'), 'w').write(c.stdout + c.stderr)
    tti = {}; cur = None
    for line in (c.stdout + c.stderr).split('\n'):
        m = re.search(r"function 'f_(\w+)'", line)
        if m: cur = m.group(1); tti[cur] = 0; continue
        m = re.search(r'cost of (\d+|Invalid) for instruction:\s+(.*)', line)
        if m and cur and not re.search(r'= load |^store |^ret ', m.group(2).strip()):
            tti[cur] = None if m.group(1) == 'Invalid' or tti[cur] is None else tti[cur] + int(m.group(1))
    mc = os.path.join(out, 'ops.mcode'); crashed = {}
    src = open(ll).read()
    for _ in range(60):          # a back-end crash on one function: record it, drop its body, run again
        open(os.path.join(out, 'ops_run.ll'), 'w').write(src)
        e = subprocess.run([f'{B}/llc', '-march=apara', '-O2', os.path.join(out, 'ops_run.ll'), '-o', os.path.join(out, 'ops.s'),
                            f'-apara-mcode={mc}', f'-apara-data-map={out}/dm', f'-apara-layout={out}/lay',
                            f'-apara-layout-json={out}/lay.json'] + XF, capture_output=True, text=True)
        if e.returncode == 0: break
        m = re.search(r"on function '@f_(\w+)'", e.stderr)
        if not m: break
        why = (re.search(r'LLVM ERROR: [^\n]*', e.stderr) or re.search(r'Assertion[^\n]*', e.stderr))
        crashed[m.group(1)] = why.group(0)[:110] if why else 'crash'
        src = re.sub(r'define void @f_' + m.group(1) + r'\((.*?)\) \{.*?\n\}', lambda x: 'declare void @f_' + m.group(1) + '(' + x.group(1) + ')', src, count=1, flags=re.S)
    open(os.path.join(out, 'llc.err'), 'w').write(e.stderr)
    open(os.path.join(out, 'crashed.tsv'), 'w').write(''.join(f'{k}\t{v}\n' for k, v in crashed.items()))
    em = count_mcode(open(mc).read()) if os.path.exists(mc) else {}
    with open(os.path.join(out, 'ops.tsv'), 'w') as f:
        f.write('op\tin\tout\tTTI\tEMIT\tIDEAL\tTTI/EMIT\tEMIT/IDEAL\tideal_note\n')
        for name, tin, tout, body, ideal, note in OPS:
            base = em.get('f_BASE_' + '_'.join(nm(t) for t in tuple(tin)))
            ex = em.get('f_' + name); emit = ex - base if ex is not None and base is not None else None
            t = tti.get(name)
            r1 = f'{t / emit:.1f}' if t is not None and emit else ''
            r2 = f'{emit / ideal:.1f}' if emit is not None and ideal else ''
            if name in crashed: emit = None; note = 'BACK-END CRASH: ' + crashed[name] + ' | ' + note
            f.write(f"{name}\t{' '.join(tin)}\t{tout}\t{'' if t is None else t}\t{'' if emit is None else emit}\t"
                    f"{'' if ideal is None else ideal}\t{r1}\t{r2}\t{note}\n")
    print('ops', len(OPS), 'crashed', len(crashed), 'llc rc', e.returncode, '->', os.path.join(out, 'ops.tsv'))

if __name__ == '__main__':
    main()
