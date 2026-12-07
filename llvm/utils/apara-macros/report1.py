#!/usr/bin/env python3
"""report1.py SRC.c RUNDIR [--clang-flags "..."] [--json OUT] : COMPILE-1 REPORT of the two-compile converter flow.
Reads what the FIRST (plain C) compile already produced -- nothing is predicted:
  - ticks per loop: simulator trace (RUNDIR/m.log.gz) + block -> source line map (RUNDIR/lines.txt, T1_PROFILE_LINES=1)
  - why a loop was / was not vectorized: clang remarks (loop-vectorize, slp-vectorizer), one extra clang -S run (~0.05 s)
  - special instructions used: executed $dot / $pack / word loads per loop
SELECTED = hot (loops covering >= 90 % of kernel ticks, innermost attribution) AND failed (no vectorized-loop remark and
no executed $dot). Loops come from the C text (for / while / do headers, brace or single statement bodies)."""
import gzip, json, os, re, subprocess, sys, collections
sys.path.insert(0, os.path.expanduser('~/complier_hybrid/complier_hybrid_gates/ipb/llvm'))
from slot_attr import bundles

def loops_of(src):
    """[(header_line, first_line, last_line)] for every for / while / do in the file (1-based lines)."""
    t = open(src).read(); out = []
    line_at = lambda i: t.count('\n', 0, i) + 1
    def match(i, o, c):                      # index of the bracket closing t[i] == o
        d = 0
        for j in range(i, len(t)):
            if t[j] == o: d += 1
            elif t[j] == c:
                d -= 1
                if d == 0: return j
        return len(t) - 1
    def stmt_end(i):                         # end index of the statement starting at / after i
        while t[i].isspace(): i += 1
        if t[i] == '{': return match(i, '{', '}')
        m = re.match(r'(for|while|if|switch)\b\s*\(', t[i:])
        if m:
            j = match(i + m.end() - 1, '(', ')') + 1
            e = stmt_end(j)
            k = e + 1
            while k < len(t) and t[k].isspace(): k += 1
            if m.group(1) == 'if' and t.startswith('else', k): return stmt_end(k + 4)
            return e
        d = 0
        for j in range(i, len(t)):
            if t[j] in '({[': d += 1
            elif t[j] in ')}]': d -= 1
            elif t[j] == ';' and d == 0: return j
        return len(t) - 1
    for m in re.finditer(r'\b(for|while)\s*\(|\bdo\b', t):
        if t[:m.start()].rstrip().endswith('}') and m.group(0).startswith('while'):
            # `} while (...)` of a do loop: skip (the do header carries it)
            if re.search(r'\bdo\s*\{[^{}]*$', t[:m.start()]) is None: pass
        i = m.end() - 1 if m.group(0).endswith('(') else m.end()
        if m.group(0).endswith('('):
            j = match(i, '(', ')') + 1
            k = j
            while k < len(t) and t[k].isspace(): k += 1
            if t[k] == ';': continue          # `} while (c);` tail of a do loop
            e = stmt_end(j)
        else:
            e = stmt_end(i)
        out.append((line_at(m.start()), line_at(m.start()), line_at(e)))
    return out

def func_starts(src):
    """function name -> line of its definition (the base of `name:offset` in lines.txt)."""
    st = {}
    for n, l in enumerate(open(src), 1):
        m = re.match(r'^[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\([^;]*$', l)
        if m and m.group(1) not in ('if', 'for', 'while', 'switch', 'return'): st.setdefault(m.group(1), n)
    return st

def remarks(src, flags):
    cmd = [os.path.expanduser('~/llvm_src/build/bin/clang'), '--target=apara', '-O2', *flags.split(), '-S', '-emit-llvm',
           src, '-o', os.devnull, '-Rpass=loop-vectorize|slp-vectorizer', '-Rpass-missed=loop-vectorize|slp-vectorizer',
           '-Rpass-analysis=loop-vectorize']
    r = subprocess.run(cmd, capture_output=True, text=True)
    rm = collections.defaultdict(list)
    for l in r.stderr.split('\n'):
        m = re.search(re.escape(os.path.basename(src)) + r':(\d+):\d+: remark: (.*?) \[-Rpass', l)
        if m and m.group(2) not in rm[int(m.group(1))]: rm[int(m.group(1))].append(m.group(2))
    return rm

def main():
    a = sys.argv[1:]; src, run = a[0], a[1]
    flags = a[a.index('--clang-flags') + 1] if '--clang-flags' in a else ''
    jout = a[a.index('--json') + 1] if '--json' in a else None
    text = open(src).read().split('\n')
    kb = next((i for i, l in enumerate(text, 1) if 'KERNEL BEGIN' in l), 1)
    ke = next((i for i, l in enumerate(text, 1) if 'KERNEL END' in l), len(text))
    fs = func_starts(src)
    # 2026-12-06 kernel fix (flow/kernel_lines.py): helpers called from the kernel count; WORK mode leaves out
    # reference / check / setup code. --markers keeps marker lines + called helpers.
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'flow'))
    from kernel_lines import kernel_lines
    isk, kinfo = kernel_lines(src, work='--markers' not in a)
    blines = {}
    for l in open(os.path.join(run, 'lines.txt')):
        p = l.rstrip('\n').split('\t'); ls = set()
        for x in p[2:]:
            fn, rest = x.split(':', 1)
            if fn in fs: ls.add(fs[fn] + int(rest.split('.')[0]))
        blines[p[0]] = sorted(ls)
    B = bundles(os.path.join(run, 'm.aligned.mcode')); lab = {}; cur = None; ops = {}
    for bb in B:
        for x in bb['labels']: cur = x
        lab[bb['pc']] = cur
        ops[bb['pc']] = [i.strip().split()[0] for i in bb['ins'] if i.strip() and not i.strip().startswith('$null')]
        ops[bb['pc']] += ['$ldw' for i in bb['ins'] if re.match(r'\s*\$ld \(\$(u64|i64|u128|u256|v)', i)]
    pcticks = collections.Counter()
    with gzip.open(os.path.join(run, 'm.log.gz'), 'rt', errors='replace') as f:
        for l in f:
            if 'McodeInstructionBundle' in l and 'pc=0x' in l: pcticks[int(l.split('pc=0x')[1].split()[0], 16)] += 1
    L = loops_of(src)
    inner = lambda ln: min((x for x in L if x[1] <= ln <= x[2]), key=lambda x: x[2] - x[1], default=None)
    lt = collections.Counter(); ld = collections.Counter(); lw = collections.Counter(); lp = collections.Counter()
    kticks = 0
    for pc, n in pcticks.items():
        ls = blines.get(lab.get(pc), [])
        if not ls: continue
        lsk = [x for x in ls if isk(x)]
        if not lsk: continue
        kticks += n
        tgt = collections.Counter(inner(x) for x in lsk)
        for lp_, c in tgt.items():                       # a block on several lines: ticks split by line share
            w = n * c / len(lsk); lt[lp_] += w
            ld[lp_] += w * ops[pc].count('$dot') / 1; lw[lp_] += w * ops[pc].count('$ldw'); lp[lp_] += w * ops[pc].count('$pack')
    rm = remarks(src, flags)
    rows = []
    for lo in sorted((x for x in L if isk(x[0])), key=lambda x: -lt[x]):
        r = rm.get(lo[0], [])
        vec = any(x.startswith('vectorized loop') for x in r)
        rows.append(dict(line=lo[0], end=lo[2], ticks=round(lt[lo]), share=lt[lo] / max(kticks, 1), dot=round(ld[lo]),
                         wordld=round(lw[lo]), pack=round(lp[lo]), vectorized=vec, remarks=r, code=text[lo[0] - 1].strip()))
    cum = 0
    for r in rows:
        r['hot'] = cum < 0.90 and r['ticks'] > 0; cum += r['share']
        r['failed'] = not r['vectorized'] and r['dot'] == 0
        r['selected'] = r['hot'] and r['failed']
    rest = kticks - sum(lt[x] for x in L if isk(x[0]))
    print(f'# compile-1 report: {os.path.basename(src)}  kernel lines {kb}-{ke}  kernel ticks {kticks}'
          f'  (outside any loop: {round(rest)})\n')
    print(f"kernel = {kinfo['mode']}" + ''.join(f'; NOTE: {w}' for w in kinfo['warnings']) + '\n')
    print('| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |')
    print('|---|---|---|---|---|---|---|---|---|---|---|')
    for r in rows:
        say = '; '.join(x.replace('loop not vectorized: ', '') for x in r['remarks'] if x != 'loop not vectorized') or '-'
        print(f"| {r['line']} `{r['code'][:40]}` | {r['line']}-{r['end']} | {100 * r['share']:.1f} % | {r['ticks']:,} | "
              f"{r['dot']:,} | {r['wordld']:,} | {'yes' if r['vectorized'] else 'no'} | {'yes' if r['hot'] else ''} | "
              f"{'yes' if r['failed'] else ''} | {'**YES**' if r['selected'] else ''} | {say[:160]} |")
    if jout: json.dump(dict(src=src, kernel=[kb, ke], kernel_mode=kinfo['mode'], kernel_warnings=kinfo['warnings'], kticks=kticks, loops=rows), open(jout, 'w'), indent=1)

if __name__ == '__main__':
    main()
