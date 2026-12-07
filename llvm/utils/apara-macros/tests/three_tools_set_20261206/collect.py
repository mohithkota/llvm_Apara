#!/usr/bin/env python3
"""collect.py : three-tools trust matrix -> RESULT.md, judged by CRITERIA.md (written before the run).
Per cell: result, check2 vs c1, align_audit, kernel ticks, image md5. Per program and tool: TRUST / MISJUDGE / DEFECT."""
import os, re, subprocess, json, hashlib, collections
T = os.path.dirname(os.path.abspath(__file__)); APM = os.path.abspath(os.path.join(T, '..', '..'))
CFG = ['c1', 'mv', 'fvw4', 'wg', 'dot', 'fvi1', 'k1', 'k4']
progs = [os.path.basename(l.strip())[:-2] for l in open(os.path.join(T, 'sources.txt')) if l.strip()]

def cell(p, c):
    o = os.path.join(T, 'out', p, c); d = dict(ok=False)
    if not os.path.exists(os.path.join(o, 'result.txt')): return dict(d, res='missing')
    res = open(os.path.join(o, 'result.txt')).read().split('\n')[0]; d['res'] = res.split()[0] if res else '?'
    kt = re.search(r'kernel ticks (\d+)', open(os.path.join(o, 'kernel.txt')).read() if os.path.exists(os.path.join(o, 'kernel.txt')) else '')
    d['kt'] = int(kt.group(1)) if kt else None
    mc = os.path.join(o, 'run', 'm.mcode'); d['md5'] = hashlib.md5(open(mc, 'rb').read()).hexdigest()[:10] if os.path.exists(mc) else None
    if d['res'].startswith('PASS'):
        d['align'] = subprocess.run(['python3', f'{APM}/flow/align_audit.py', os.path.join(o, 'run')], capture_output=True, text=True).stdout.strip()
        if c == 'c1': d['correct'] = True
        else:
            chk = subprocess.run(['python3', f'{APM}/flow/check2.py', os.path.join(T, 'out', p, 'c1'), o], capture_output=True, text=True).stdout
            d['correct'] = 'VERDICT: CORRECT' in chk
        d['ok'] = d['correct'] and d['align'].startswith('ALIGN ok')
        try:
            rep = json.load(open(os.path.join(o, 'report1.json'))); d['vec'] = sum(1 for lp in rep['loops'] if lp.get('vectorized'))
        except Exception: d['vec'] = None
    return d

L = ['# Three tools trust matrix -- result (judged by CRITERIA.md)', '',
     '| program | ' + ' | '.join(CFG) + ' | lanes | word windows | chain split |', '|---|' + '---|' * (len(CFG) + 3)]
tally = collections.Counter(); defects = []
for p in progs:
    C = {c: cell(p, c) for c in CFG}; k1 = C['c1'].get('kt')
    def t(c):
        d = C[c]
        if d.get('res') == 'missing': return 'missing'
        if not d['ok']: defects.append((p, c, d.get('res'), d.get('correct'), d.get('align', '')[:60])); return f"**DEFECT** {d.get('res')}"
        return f"{d['kt']}" + (f" x{d['kt'] / k1:.2f}" if k1 and c != 'c1' else '')
    row = [t(c) for c in CFG]
    ok = lambda c: C[c].get('ok') and C[c].get('kt')
    # lanes: judged where c1 refuses (no vectorised kernel loop)
    if not ok('c1') or not ok('fvw4'): lan = 'n/a'
    elif C['c1'].get('vec'): lan = f"c1 vectorised ({C['c1']['vec']}); fvw4 x{C['fvw4']['kt'] / k1:.2f}"
    else: lan = 'MISJUDGE (lanes faster)' if C['fvw4']['kt'] < 0.97 * k1 else 'TRUST (refusal right)'
    # word windows: never > 1 % slower; identical image where it does not fire
    if not ok('mv'): ww = 'n/a'
    elif C['mv']['md5'] == C['c1']['md5']: ww = 'not fired (identical)'
    else: ww = ('MISJUDGE (slower)' if C['mv']['kt'] > 1.01 * k1 else 'TRUST (fired, ') + (f"x{C['mv']['kt'] / k1:.2f})" if C['mv']['kt'] <= 1.01 * k1 else f" x{C['mv']['kt'] / k1:.2f}")
    # chain split: c1 within 3 % of the best of c1 / k1 / k4 / fvi1
    alts = [C[c]['kt'] for c in ('c1', 'k1', 'k4', 'fvi1') if ok(c)]
    cs = 'n/a' if not ok('c1') else ('TRUST' if k1 <= 1.03 * min(alts) else f"MISJUDGE (best x{min(alts) / k1:.2f})")
    for name, v in (('lanes', lan), ('words', ww), ('chain', cs)):
        tally[(name, v.split(' ')[0])] += 1
    L.append(f"| {p} | " + ' | '.join(row) + f" | {lan} | {ww} | {cs} |")
L += ['', '## Tally', '| tool | verdict | programs |', '|---|---|---|'] + [f'| {a} | {b} | {n} |' for (a, b), n in sorted(tally.items())]
L += ['', '## Defects (wrong output or misaligned access)'] + ([f'- {p} {c}: {r} correct={co} {al}' for p, c, r, co, al in defects] or ['none'])
open(os.path.join(T, 'RESULT.md'), 'w').write('\n'.join(L) + '\n'); print('\n'.join(L))
