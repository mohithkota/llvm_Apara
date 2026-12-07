#!/usr/bin/env python3
"""planner2.py -- APARA planner v2 (2026-12-06): uses the COMPILER'S OWN MECHANISMS, no text guessing.

Owner: the planner must use the mechanisms that exist (docs/PLANNER_SPEC.md generator -> ranker -> judge;
llvm_frontend/plan/DECISION_ARCHITECTURE.md shared judges), not regexes on source lines, marker lines or names.

  scope      which code is kernel: call-site chains of the line map (flow/kernel_lines.py block_status,
             -apara-line-map-inline) -- name-free
  frequency  measured ticks per loop: simulator trace (run/m.log.gz) summed over the loop's block labels
             (APARALoopCost pre-emit `apara-loop-label ... labels=`) -- the profile judge
  machine    per innermost loop and iteration: N instructions, M memory ops, D divides, Rec loop-carried chain,
             pressure vs 28 registers (APARALoopCost `apara-loop-cost`, -apara-loop-cost-report in compile.sh) -- the
             machine-model judge; APARA facts only (8 slots, 4 memory ops, 1 divide, 28 registers)
  legality   instruction families only where the IR has their work (planner.py isa_gate: e.g. $dot needs a multiply
             of loaded data feeding an add)
  generator  the limiting resource of each hot loop picks the pieces that attack it
  ranker     predicted ticks saved = measured loop ticks x (1 - new bound / measured ticks per iteration), the new
             bound computed from N, M, D, Rec with APARA's machine rules -- nothing learned from studied programs
  judge      unchanged: build the top candidates, simulator + check2

usage: planner2.py plan C1DIR      (C1DIR from flow/compile.sh, with run/llc.err holding the loop-cost report)
"""
import gzip, json, math, os, re, sys, collections
HERE = os.path.dirname(os.path.abspath(__file__))
APM = os.path.expanduser('~/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros')
sys.path.insert(0, os.path.join(APM, 'flow')); sys.path.insert(0, HERE)
sys.path.insert(0, os.path.expanduser('~/complier_hybrid/complier_hybrid_gates/ipb/llvm'))
from kernel_lines import block_status, func_ranges
from slot_attr import bundles
WIDTH, MEM, DIV, REGS = 8, 4, 1, 28                       # APARAFacts.h: issue width, memory lanes, divide lanes, pool

def loop_facts(run):
    est, lab = {}, {}
    for l in open(os.path.join(run, 'llc.err'), errors='replace'):
        m = re.match(r'apara-loop-cost (\S+) header=(\S+) blocks=(\d+) N=(\d+) M=(\d+) D=(\d+) Rec=(\d+) mii=(\d+) '
                     r'est=(\d+) pressure=(\d+)', l)
        if m:
            f, h = m.group(1), m.group(2)
            est[(f, h)] = dict(fn=f, header=h, blocks=int(m.group(3)), N=int(m.group(4)), M=int(m.group(5)),
                               D=int(m.group(6)), Rec=int(m.group(7)), mii=int(m.group(8)), est=int(m.group(9)),
                               pressure=int(m.group(10)))
        m = re.match(r'apara-loop-label (\S+) header=(\S+) label=(\S+) labels=(\S+)', l)
        if m: lab[(m.group(1), m.group(2))] = dict(head=m.group(3), labels=m.group(4).split(','))
    return [dict(est[k], **lab[k]) for k in est if k in lab]

def label_ticks(run):
    B = bundles(os.path.join(run, 'm.aligned.mcode')); lab = {}; first = {}; cur = None
    for bb in B:
        for x in bb['labels']:
            cur = x; first.setdefault(x, bb['pc'])
        lab[bb['pc']] = cur
    t = collections.Counter(); hits = collections.Counter()
    with gzip.open(os.path.join(run, 'm.log.gz'), 'rt', errors='replace') as fh:
        for l in fh:
            if 'McodeInstructionBundle' in l and 'pc=0x' in l:
                pc = int(l.split('pc=0x')[1].split()[0], 16); t[lab.get(pc)] += 1; hits[pc] += 1
    return t, {x: hits[pc] for x, pc in first.items()}

def src_lines(run, src, labels):
    R = func_ranges(src); out = set()
    want = set(labels)
    for l in open(os.path.join(run, 'lines.txt')):
        p = l.rstrip('\n').split('\t')
        if p[0] not in want: continue
        for x in p[2:]:
            fn, rest = x.split('@')[0].split(':', 1)
            if fn in R: out.add(R[fn][0] + int(rest.split('.')[0]))
    return sorted(out)

def loop_mix(run, labels):
    """static instruction classes in the loop's final bundles (compiler output): lane ops, $dot, word loads, spills"""
    B = bundles(os.path.join(run, 'm.aligned.mcode')); want = set(labels); cur = None; c = collections.Counter()
    for bb in B:
        for x in bb['labels']: cur = x
        if cur not in want: continue
        for i in bb['ins']:
            i = i.strip()
            if not i or i.startswith('$null'): continue
            if i.startswith('$v') or '($v' in i: c['lane'] += 1
            if i.startswith('$dot') or i.startswith('$accumulate'): c['dot'] += 1
            if re.match(r'\$ld \(\$(u64|i64|u128|u256)\)', i) and '$r26' not in i and '$r27' not in i: c['wordld'] += 1
            if re.match(r'\$(ld|st)\b', i) and ('[$r26' in i or '[$r27' in i): c['spill'] += 1
            if i.startswith('?'): c['branch'] += 1
            c['all'] += 1
    return c

def diagnose(lp):
    """limiting resource of one loop iteration by APARA's machine rules"""
    b = {'instructions': math.ceil(lp['N'] / WIDTH), 'memory': math.ceil(lp['M'] / MEM), 'divides': lp['D'] * DIV,
         'chain': lp['Rec']}
    lim = max(b, key=b.get)
    return b, lim

def pieces(lp, b, fams, mix):
    """candidate pieces with predicted ticks saved per iteration (APARA machine rules):
    resource pieces close (model bound - new bound); the gap (measured - model bound: spills, latency, ordering) is
    closed only by pieces that attack it (pressure relief, interleaving independent work)."""
    P = lp['per']; Bm = max(max(b.values()), 1); gap = max(0.0, P - Bm); out = []
    nb = lambda **kw: max(kw.get('instructions', b['instructions']), kw.get('memory', b['memory']),
                          kw.get('divides', b['divides']), kw.get('chain', b['chain']), 1)
    def add(name, newb, closes_gap=0.0):
        out.append((name, newb, (Bm - newb) + closes_gap * gap))
    if lp['pressure'] > REGS:
        add(f"relieve pressure {lp['pressure']} > {REGS} (spill ops in loop: {mix['spill']}): less unroll / split the loop",
            Bm, 1.0)
    if b['chain'] >= 2 or gap > 0.5 * Bm:
        add('B3/B8 independent copies / interleave independent iterations (split the chain)',
            nb(chain=math.ceil(b['chain'] / 2)), 0.5)
    if b['memory'] >= 2 and fams.get('wide_load') and mix['wordld'] < lp['M']:
        add('B1 word loads (+ B2 load once): narrow accesses 4 per word', nb(memory=math.ceil(b['memory'] / 4)))
    if fams.get('dot') and not mix['dot']:
        add('B13 $dot / $accumulate: 4 multiply-adds per instruction', nb(instructions=math.ceil(b['instructions'] / 2)))
    if fams.get('vector_arith') and not mix['lane']:
        add('B12 lane $v (+ $replicate): 4 lanes per instruction', nb(instructions=math.ceil(b['instructions'] / 2)))
    if fams.get('vreduce') and not mix['lane']:
        add('B11 $vreduce: one instruction per word of lanes', nb(instructions=math.ceil(b['instructions'] * 3 / 4)))
    if lp['blocks'] > 1 and fams.get('cmov'):
        add(f"B6 $cmov: {lp['blocks']} blocks -> fewer branches (1 branch per bundle)", Bm, 0.25)
    if b['divides'] >= 1:
        add('B4 exact reciprocal / B5 table: no divide in the loop', nb(divides=0, instructions=b['instructions'] + 1))
    return [(n_, nb_, s_) for n_, nb_, s_ in out if s_ > 0], gap

def plan(c1):
    run = os.path.join(c1, 'run'); src = next(os.path.join(c1, 'src', f) for f in os.listdir(os.path.join(c1, 'src'))
                                              if f.endswith('.c'))
    sys.path.insert(0, HERE); import planner as P1
    st, info = block_status(run, src)
    ticks, heads = label_ticks(run)
    kt = sum(n for x, n in ticks.items() if st.get(x))
    f = P1.features(c1, src); fams_p, _ = P1.predict(json.load(open(os.path.join(HERE, 'train', 'table.json'))), f)
    gated, gone = P1.isa_gate(c1, f, {k: 1.0 for k in fams_p})              # legality only: which families have work
    fams = {k: v > 0 for k, v in gated.items()}
    loops = []
    for lp in loop_facts(run):
        if not any(st.get(x) for x in lp['labels']): continue
        t = sum(ticks.get(x, 0) for x in lp['labels']); it = heads.get(lp['head'], 0)
        if not t or not it: continue
        lp.update(ticks=t, iters=it, per=t / it, lines=src_lines(run, src, lp['labels']))
        loops.append(lp)
    loops.sort(key=lambda x: -x['ticks'])
    print(f"# APARA planner v2 plan: {os.path.basename(src)}\n")
    print(f"kernel: {info['mode']}; line map: {info.get('line_map', '?')}; kernel ticks {kt:,}")
    print(f"families with work in the IR (legality): {', '.join(k for k, v in fams.items() if v) or 'none'}"
          + (f"; removed: {', '.join(gone)}" if gone else '') + '\n')
    print('| loop (source lines) | ticks | share | iterations | ticks/iter | N/8 | M/4 | D | chain | limit | pressure |')
    print('|---|---|---|---|---|---|---|---|---|---|---|')
    cands = []
    for lp in loops:
        b, lim = diagnose(lp); share = lp['ticks'] / max(kt, 1)
        ln = lp['lines']; lt = f"{ln[0]}-{ln[-1]}" if ln else '?'
        print(f"| {lp['header']} ({lt}) | {lp['ticks']:,} | {100 * share:.1f} % | {lp['iters']:,} | {lp['per']:.1f} | "
              f"{b['instructions']} | {b['memory']} | {b['divides']} | {b['chain']} | **{lim}** | {lp['pressure']}"
              f"{' SPILL' if lp['pressure'] > REGS else ''} |")
        if share < 0.05: continue
        mix = loop_mix(run, lp['labels'])
        print(f"|  already in the loop: lanes {mix['lane']}, $dot {mix['dot']}, word loads {mix['wordld']}, "
              f"spill ld/st {mix['spill']}, branches {mix['branch']} of {mix['all']} instructions | | | | | | | | | | |")
        ps, gap = pieces(lp, b, fams, mix)
        for name, nb, per_save in ps:
            cands.append((per_save * lp['iters'], lp['header'], lt, name, nb, gap))
    cands.sort(key=lambda x: -x[0])
    print('\n## ranked pieces (predicted ticks saved by APARA machine rules; build + measure the top ones)')
    for i, (save, h, lt, name, nb, gap) in enumerate(cands[:10], 1):
        print(f"{i}. loop {h} ({lt}): {name} -> bound {nb}/iter; predicted saving {save:,.0f} ticks"
              + (f"  [measured exceeds the model bound by {gap:.1f} ticks/iter: spills / latency / ordering]" if gap > 0.5 else ''))
    if not cands: print('none: no hot kernel loop with a limiting resource the pieces attack')
    tops = {}
    for save, h, lt, name, nb, gap in cands:
        tops.setdefault(h, []).append(name.split(':')[0].split(' (')[0])
    if tops:
        h0 = max(tops, key=lambda h: sum(c[0] for c in cands if c[1] == h))
        ps = tops[h0]
        print(f"\n## candidates to build for the hottest loop {h0} (judge: simulator + check2)")
        print(f"1. {' + '.join(ps[:3])}")
        if len(ps) > 1: print(f"2. {' + '.join(ps[:2])}")
        print(f"3. {ps[0]}")

if __name__ == '__main__':
    if len(sys.argv) > 2 and sys.argv[1] == 'plan': plan(sys.argv[2])
    else: print(__doc__)
