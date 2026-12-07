#!/usr/bin/env python3
"""diag1.py C1DIR : DIAGNOSIS from COMPILE 1 only (no tries). For every hot loop of the kernel: where the ticks go and
WHY, as measurable signals from the IR (m.ll, debug lines) + the trace (report1.json). Each signal names the problem,
not a recipe; the menu of APARA building blocks that attack that problem is listed next to it (to be searched, not fixed).
Signals:
  S-BOUND  ticks per iteration vs resource bound (instr/8, memory ops/4): far above -> serial (dependencies), near -> too many instructions
  S-NARROW narrow loads (i8/i16/i32) with an affine index in the induction variable -> several elements per word
  S-RMW    load + store of the same array with a DATA-DEPENDENT index in one iteration -> loop-carried memory chain
  S-DIV    division / remainder in the loop (latency, not pipelined); invariant divisor; dividend range from a narrow load
  S-SMALLDOM a value computed only from a narrow loaded value (<= 8 bits: 256 cases) -> fewer distinct inputs than iterations
  S-BRANCH conditional branches per iteration that only choose values (no stores / calls under them)
  S-REDUCE loop-carried scalar updated by compare + select / branch (max / min / argmax / sum)
  S-SPILL  spill loads / stores in the loop
  S-IDIOM  LLVM already recognised a named operation (llvm.ctpop / bitreverse / ctlz ...) that APARA lacks as one instruction"""
import json, os, re, sys, collections

MENU = {'S-BOUND serial': 'independence: unroll, independent copies, reassociation, reuse order',
        'S-BOUND count': 'fewer instructions: wide loads, $dot / $v lane ops, $slice, $pack',
        'S-NARROW': 'word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce',
        'S-RMW': 'break the memory chain (independent copies, reorder) -- legality: values must not overflow',
        'S-DIV': 'reciprocal multiply (prove exact for the whole input range) or table',
        'S-SMALLDOM': 'table of the function, built once (if domain < iterations)',
        'S-BRANCH': '$cmov (select) / arithmetic min-max',
        'S-REDUCE': '$cmov tree / $vreduce max-min-+ / split accumulators',
        'S-SPILL': 'less unroll / fewer live values',
        'S-IDIOM': 'APARA has no single instruction for this named operation: build it from APARA instructions (lane ops on several values per register)'}

def dbg_lines(ll):
    loc = {}
    for m in re.finditer(r'^!(\d+) = !DILocation\(line: (\d+)', ll, re.M): loc[m.group(1)] = int(m.group(2))
    return loc

def main():
    c1 = sys.argv[1]; run = os.path.join(c1, 'run')
    rep = json.load(open(os.path.join(c1, 'report1.json')))
    ll = open(os.path.join(run, 'm.ll')).read(); loc = dbg_lines(ll)
    insts = []
    for l in ll.split('\n'):
        m = re.search(r'!dbg !(\d+)', l)
        if m and m.group(1) in loc and not l.lstrip().startswith(('call void @llvm.dbg', 'call void @llvm.lifetime')):
            insts.append((loc[m.group(1)], l.strip()))
    src = open(rep['src']).read().split('\n')
    print(f"# compile-1 diagnosis: {os.path.basename(rep['src'])}  kernel ticks {rep['kticks']:,}\n")
    loops = rep['loops']
    for lp in loops:
        if not lp['hot']: continue
        lo, hi = lp['line'], lp['end']
        inner = [x for x in loops if x is not lp and lo <= x['line'] and x['end'] <= hi]
        body = [s for ln, s in insts if lo <= ln <= hi and not any(x['line'] <= ln <= x['end'] for x in inner)]
        bl = [ln for ln, s in insts if lo <= ln <= hi]
        # trip count: from the C header `i < N` with a constant macro, else unknown
        def tripof(x):
            mm = re.search(r'<\s*(\w+)', src[x['line'] - 1]); st = re.search(r'\+=\s*(\d+)', src[x['line'] - 1])
            if not mm: return None
            name = mm.group(1); dm = re.search(r'#define\s+' + name + r'\s+(\d+)', '\n'.join(src))
            n = int(dm.group(1)) if dm else (int(name) if name.isdigit() else None)
            return n // int(st.group(1)) if n and st else n
        # executions of this loop's body = its trip x the trips of every enclosing loop (constant trips only)
        trip = 1
        for x in loops:
            if x['line'] <= lo and hi <= x['end']:
                t = tripof(x); trip = trip * t if (trip and t) else None
        # IR copies of one body (LLVM unrolled it): highest .N suffix + 1 on value names in the body
        U = 1 + max([int(m) for s_ in body for m in re.findall(r'%[A-Za-z_][\w]*?\.(\d+)\b', s_.split('=')[0])] or [0])
        sig = []
        ticks = lp['ticks']; per = ticks / trip if trip else None
        loads = [s for s in body if re.search(r'= load ', s)]; stores = [s for s in body if re.match(r'store ', s)]
        nmem = len(loads) + len(stores)
        # static IR count per iteration (approximate executed count by the trace ratio below)
        nir = len([s for s in body if re.match(r'(%\S+ = |store |br |call )', s)])
        if per:
            nir, nmem = nir / U, nmem / U
            rb = max(nir / 8, nmem / 4)
            kind = 'serial' if per > 2.5 * rb else 'count'
            sig.append((f'S-BOUND {kind}', f'{per:.1f} ticks / iteration vs resource bound {rb:.1f} '
                        f'({nir:.1f} IR instr / 8, {nmem:.1f} memory ops / 4; IR body = {U} unrolled copies) -> x{per / max(rb, 0.01):.1f}'))
        narrow = [s for s in loads if re.search(r'= load (i8|i16|i32),', s)]
        if narrow: sig.append(('S-NARROW', f'{len(narrow)} narrow load(s): ' + '; '.join(sorted({re.search(r"load (i\d+)", s).group(1) for s in narrow}))))
        # RMW: a store whose pointer operand is also loaded in the body, index from a loaded value (not the IV)
        lptr = {re.search(r'ptr (%[\w.]+)', s).group(1) for s in loads if re.search(r'ptr (%[\w.]+)', s)}
        sptr = {re.search(r', ptr (%[\w.]+)', s).group(1) for s in stores if re.search(r', ptr (%[\w.]+)', s)}
        both = lptr & sptr
        if both:
            geps = [s for s in body if re.search(r'getelementptr', s) and any(s.startswith(p + ' ') for p in both)]
            sig.append(('S-RMW', f'{len(both)} address(es) loaded AND stored in one iteration ({", ".join(sorted(both))[:60]}); '
                        f'index data-dependent: {"yes" if geps else "unknown"}'))
        div = [s for s in body if re.search(r'= (s|u)(div|rem) ', s)]
        if div: sig.append(('S-DIV', f'{len(div)} division/remainder: ' + '; '.join(s.split('=')[1].strip()[:50] for s in div)))
        zext8 = [s for s in body if re.search(r'= (zext|sext) i8 ', s)]
        if zext8 and (div or len(body) > 10) and trip and trip > 256:
            sig.append(('S-SMALLDOM', f'value from an 8-bit load ({len(zext8)} extend) feeds the loop\'s computation: 256 cases < {trip} iterations'))
        brs = [s for s in body if re.match(r'br i1 ', s)]; sel = [s for s in body if '= select ' in s]
        if brs: sig.append(('S-BRANCH', f'{len(brs)} conditional branch(es), {len(sel)} select(s) in the body'))
        cmp_sel = [s for s in body if re.search(r'= icmp ', s)]
        if lp.get('remarks') and any('reduction' in r for r in lp['remarks']):
            sig.append(('S-REDUCE', 'compiler: "value that could not be identified as reduction" -> scalar compare/update chain'))
        idi = collections.Counter(m for s_ in body for m in re.findall(r'@llvm\.(ctpop|ctlz|cttz|bitreverse|bswap|fshl|fshr|smax|smin|umax|umin|abs)\b', s_))
        if idi: sig.append(('S-IDIOM', 'IR names: ' + ', '.join(f'{k} x{v}' for k, v in idi.items()) + ' (expanded to scalar ops by the back end)'))
        spills = sum(1 for s in body if 'spill' in s)
        print(f"## loop line {lo} `{lp['code'][:50]}`  {100 * lp['share']:.1f} % of kernel, {ticks:,} ticks"
              + (f", body executed {trip:,} times" if trip else ''))
        print('| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |\n|---|---|---|')
        for k, v in sig: print(f'| {k} | {v} | {MENU.get(k, MENU.get(k.split()[0], ""))} |')
        print()
    # the non-hot but reduction-flagged loops are listed too (cheap wins once the hot loop shrinks)
    for lp in loops:
        if not lp['hot'] and lp.get('remarks') and any('reduction' in r for r in lp['remarks']):
            print(f"- loop line {lp['line']} ({100 * lp['share']:.1f} %): S-REDUCE -- {MENU['S-REDUCE']} (becomes hot after the hot loop shrinks)")

if __name__ == '__main__':
    main()
