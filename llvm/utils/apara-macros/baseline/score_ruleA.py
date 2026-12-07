#!/usr/bin/env python3
"""score_ruleA.py RUNS TAG : closeness table, original C vs rule-A converted C, against hand (testdata/SUMMARY.tsv set1).
correct = converted PASS (simulator == gcc on the converted source) AND gcc's golden values of the converted program equal
the original's object by object (layout.json names) + return value. Kernel = KERNEL BEGIN/END lines (opmix.py)."""
import sys, os, re, json, math, statistics
O, TAG = sys.argv[1], sys.argv[2]
H = os.path.expanduser('~/complier_hybrid/complier_hybrid_gates/hil_hand_injection_ladder')
cls = {l.split('\t')[2]: l.split('\t')[1] for l in open(f'{H}/selection.tsv') if re.match(r'\d', l)}
hand = {}
for l in open(f'{H}/testdata/SUMMARY.tsv'):
    p = l.rstrip('\n').split('\t')
    if len(p) > 9 and p[1] == 'set1': hand[p[0]] = (int(p[7]), float(p[9]))
def res(d):
    r = open(f'{d}/result.txt').read() if os.path.exists(f'{d}/result.txt') else ''
    first = r.split('\n')[0] if r else ''
    st = 'PASS' if re.search(r'\bPASS\b', first) else ('WRONG' if re.search(r'FAIL|WRONG', first) else 'ERROR')
    if first.startswith('PASS_WITH_SKIPS'):   # only the gcc reference header's own tables (ap__*) skipped = PASS
        try: sk = json.load(open(f'{d}/run/m.result.json')).get('skipped', [])
        except Exception: sk = ['?']
        st = 'PASS' if all(x.startswith('ap__') for x in sk) else 'SKIPS'
    k = open(f'{d}/kernel.txt').read() if os.path.exists(f'{d}/kernel.txt') else ''
    m = re.search(r'kernel ticks (\d+)\s+instructions (\d+)\s+IPB ([\d.]+)', k)
    return st, (int(m[1]), int(m[2])) if m else (None, None), first[:80]
def golden(d):
    try:
        lay = json.load(open(f'{d}/run/m.layout.json')); w = {}
        for l in open(f'{d}/run/m.result'):
            p = l.split()
            if len(p) >= 4 and p[1] == 'mem': w[int(p[2], 16)] = p[3]
            elif len(p) >= 4 and p[1] == 'reg': w['ret ' + p[2]] = p[3]
        g = {n: [w.get(a // 8) for a, *_ in o.get('leaves', [])] for n, o in lay.items() if not n.startswith('__ap')}
        g['__return'] = sorted((k, v) for k, v in w.items() if isinstance(k, str))
        return g
    except Exception as e: return None
rows = []
for p in sorted(os.listdir(O)):
    if not os.path.isdir(f'{O}/{p}') or p not in hand: continue
    so, (kto, kio), _ = res(f'{O}/{p}/orig'); sc, (ktc, kic), fc = res(f'{O}/{p}/conv')
    go, gc = golden(f'{O}/{p}/orig'), golden(f'{O}/{p}/conv')
    same = 'same' if go is not None and go == gc else ('DIFF' if go is not None and gc is not None else '?')
    log = open(f'{O}/{p}/conv/convert.log').read() if os.path.exists(f'{O}/{p}/conv/convert.log') else ''
    n = sum(int(x) for x in re.findall(r'apara-c-convert: A (?:arith|load|cast|select) (\d+)', log))
    ht, hipb = hand[p]
    rows.append(dict(p=p, c='ML' if cls.get(p) == 'ML' else 'general', so=so, sc=sc, same=same, n=n, kto=kto, ktc=ktc,
                     ipbo=kio / kto if kto else None, ipbc=kic / ktc if ktc else None, ht=ht, hipb=hipb, fc=fc))
f = lambda x, d=2: '-' if x is None else (f'{x:.{d}f}' if isinstance(x, float) else f'{x:,}')
print(f'# Rule A closeness ({TAG})\n\nOurs = today\'s compiler (rescore.sh production flags), testdata set 1. Hand = SUMMARY.tsv set1.')
print('correct = converted PASS and gcc golden values identical to the original (objects + return value).\n')
print('| program | class | rewrites | orig | conv | golden | kernel ticks orig | kernel ticks conv | conv/orig | orig x hand | conv x hand | IPB orig | IPB conv | IPB hand |')
print('|---|---|---|---|---|---|---|---|---|---|---|---|---|---|')
for r in sorted(rows, key=lambda r: (r['c'] != 'ML', r['p'])):
    co = r['ktc'] / r['kto'] if r['kto'] and r['ktc'] else None
    print(f"| {r['p']} | {r['c']} | {r['n']} | {r['so']} | {r['sc']} | {r['same']} | {f(r['kto'])} | {f(r['ktc'])} | {f(co, 3)} | "
          f"{f(r['kto'] / r['ht'] if r['kto'] else None)} | {f(r['ktc'] / r['ht'] if r['ktc'] else None)} | {f(r['ipbo'])} | {f(r['ipbc'])} | {f(r['hipb'])} |")
print('\n| class | n | conv correct | geomean orig x hand | geomean conv x hand | median IPB orig | median IPB conv |\n|---|---|---|---|---|---|---|')
gm = lambda v: math.exp(sum(map(math.log, v)) / len(v)) if v else None
for c in ('ML', 'general'):
    R = [r for r in rows if r['c'] == c]; V = [r for r in R if r['kto'] and r['ktc']]
    ok = sum(r['sc'] == 'PASS' and r['same'] == 'same' for r in R)
    print(f"| {c} | {len(R)} | {ok}/{len(R)} | {f(gm([r['kto'] / r['ht'] for r in V]))} | {f(gm([r['ktc'] / r['ht'] for r in V]))} | "
          f"{f(statistics.median([r['ipbo'] for r in V]) if V else None)} | {f(statistics.median([r['ipbc'] for r in V]) if V else None)} |")
bad = [r for r in rows if r['sc'] != 'PASS' or r['same'] != 'same']
if bad: print('\n## Not correct / not run\n'); [print(f"- {r['p']}: conv {r['sc']} golden {r['same']} -- {r['fc']}") for r in bad]
