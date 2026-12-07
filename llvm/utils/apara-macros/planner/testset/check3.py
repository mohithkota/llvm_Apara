#!/usr/bin/env python3
"""check2.py C1DIR C2DIR : compile-2 verdict. correct = C2 PASS (only ap__* reference tables skipped) AND gcc golden
values of C2 == C1 (every object of the original by name + return value). Prints ticks, kernel ticks, IPB, x faster."""
import sys, os, re, json
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'baseline'))
c1, c2 = sys.argv[1], sys.argv[2]
def st(d):
    f = open(f'{d}/result.txt').read().split('\n')[0]
    if f.startswith('PASS_WITH_SKIPS'):
        sk = json.load(open(f'{d}/run/m.result.json')).get('skipped', [])
        return 'PASS' if all(x.startswith('ap__') for x in sk) else 'SKIPS', f
    return ('PASS' if re.match(r'PASS\b', f) else 'FAIL'), f
def gold(d):
    lay = json.load(open(f'{d}/run/m.layout.json')); w = {}
    for l in open(f'{d}/run/m.result'):
        p = l.split()
        if len(p) >= 4: w[(p[1], int(p[2], 16))] = p[3]
    g = {n: [w.get(('mem', a // 8)) for a, *_ in o.get('leaves', [])] for n, o in lay.items() if not n.startswith('__ap') and not n.startswith('ap__')}
    g['__return'] = sorted((k, v) for k, v in w.items() if k[0] == 'reg')
    return g
def kern_old(d):
    m = re.search(r'kernel ticks (\d+)\s+instructions (\d+)\s+IPB ([\d.]+)', open(f'{d}/kernel.txt').read())
    return int(m[1]), int(m[2])
def kern(d):
    m = re.search(r'kernel ticks (\d+)\s+instructions (\d+)', open(f'{d}/kernel.txt').read())
    t = int(re.search(r'ticks=(\d+)', open(f'{d}/result.txt').read().split('\n')[0])[1]); d2 = int(re.search(r'dyn_instr=(\d+)', open(f'{d}/result.txt').read().split('\n')[0])[1])
    return (int(m[1]), int(m[2])) if int(m[1]) > 0 else (t, d2)
s1, f1 = st(c1); s2, f2 = st(c2); g1, g2 = gold(c1), gold(c2)
diff = [n for n in g1 if g1[n] != g2.get(n)]
k1, k2 = kern(c1), kern(c2)
ok = s1 == 'PASS' and s2 == 'PASS' and not diff
print(f"compile 1: {s1} kernel ticks {k1[0]:,} IPB {k1[1]/k1[0]:.2f}\ncompile 2: {s2} kernel ticks {k2[0]:,} IPB {k2[1]/k2[0]:.2f}")
print(f"golden values: {'identical' if not diff else 'DIFFER in ' + ', '.join(diff)}")
print(f"VERDICT: {'CORRECT' if ok else 'NOT CORRECT'}; kernel x{k1[0]/k2[0]:.2f} {'faster' if k2[0] < k1[0] else 'slower'}"
      f" -> keep {'compile 2' if ok and k2[0] < k1[0] else 'compile 1'}")
