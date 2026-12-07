#!/usr/bin/env python3
"""collect.py : dev matrix table -- correct (check2 vs the matrix c1), kernel ticks, APARA alignment audit, kernel
loops over 28 registers (APARALoopCost), kernel loops vectorised (REPORT1)."""
import os, re, subprocess, sys, json
M = os.path.dirname(os.path.abspath(__file__)); APM = os.path.expanduser('~/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros')
sys.path.insert(0, os.path.join(APM, 'planner')); sys.path.insert(0, os.path.join(APM, 'flow'))
import planner2 as P2
CFG = ['c1', 'mv', 'mvc', 'fvw4', 'fvw4mv', 'wg', 'dot', 'fvi1']
rows = []
for p in ['m055_concat_channels', 'm047_sat_int16', 'm044_momentum_update']:
    c1 = os.path.join(M, p, 'c1'); k1 = None
    print(f'\n## {p}\n| cfg | result | correct | kernel ticks | vs c1 | align audit | loops > 28 regs | loops vectorised |')
    print('|---|---|---|---|---|---|---|---|')
    for c in CFG:
        o = os.path.join(M, p, c)
        if not os.path.exists(os.path.join(o, 'result.txt')): print(f'| {c} | missing | | | | | | |'); continue
        res = open(os.path.join(o, 'result.txt')).read().split('\n')[0]
        r0 = res.split()[0] if res else '?'
        kt = re.search(r'kernel ticks (\d+)', open(os.path.join(o, 'kernel.txt')).read() if os.path.exists(os.path.join(o, 'kernel.txt')) else '')
        kt = int(kt.group(1)) if kt else None
        if c == 'c1': k1 = kt
        ok = '-'
        if c != 'c1' and r0.startswith('PASS'):
            chk = subprocess.run(['python3', f'{APM}/flow/check2.py', c1, o], capture_output=True, text=True).stdout
            ok = 'yes' if 'VERDICT: CORRECT' in chk else 'NO'
        al = subprocess.run(['python3', f'{APM}/flow/align_audit.py', os.path.join(o, 'run')], capture_output=True, text=True).stdout.strip() if r0.startswith('PASS') else '-'
        sp = vec = '-'
        try:
            run = os.path.join(o, 'run'); src = next(os.path.join(o, 'src', f) for f in os.listdir(os.path.join(o, 'src')) if f.endswith('.c'))
            st, _ = P2.block_status(run, src)
            L = [lp for lp in P2.loop_facts(run) if any(st.get(x) for x in lp['labels'])]
            sp = f"{sum(lp['pressure'] > 28 for lp in L)} of {len(L)} (max {max([lp['pressure'] for lp in L] or [0])})"
            rep = json.load(open(os.path.join(o, 'report1.json')))
            vec = str(sum(1 for lp in rep['loops'] if lp.get('vectorized')))
        except Exception as e:
            sp = f'err {type(e).__name__}'
        vs = f'x{kt / k1:.3f}' if kt and k1 else '-'
        print(f"| {c} | {r0} | {ok} | {kt} | {vs} | {al[:60]} | {sp} | {vec} |")
