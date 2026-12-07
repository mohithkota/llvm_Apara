#!/usr/bin/env python3
"""w1_gcov_report.py BUILD RUN_ID -- executed-line map from the gcov counters of the coverage build.

Run from llvm/ of the wash worktree after scripts/w1_coverage.sh. Writes utils/apara-macros/wash/:
  executed_lines.json   {source file (relative to llvm/ or ../clang/): [executed line numbers]}
  executed_files.csv    file, instrumented lines, executed lines  (the real W2 reading list)
and marks every ledger.csv row (ORDER only, never closes a row):
  column `executed` = yes / no.  A knob counts as executed when any line that USES its variable executes
  (the cl::opt definition itself always runs at start-up). A TTI default counts as executed when any line of its body
  executes.  executed=yes rows are washed first (they shape APARA code today); executed=no rows are washed too.
"""
import csv, json, os, re, subprocess, sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor

BUILD, RUN = sys.argv[1], sys.argv[2]
ROOT = os.getcwd()                         # .../llvm-wash/llvm
WASH = os.path.join(ROOT, 'utils/apara-macros/wash')
TOP = os.path.dirname(ROOT)                # .../llvm-wash


def rel(path):
    p = os.path.realpath(path)
    if p.startswith(ROOT + '/'):
        return os.path.relpath(p, ROOT)
    if p.startswith(TOP + '/'):
        return '../' + os.path.relpath(p, TOP)
    return None


gcdas = [os.path.join(dp, f) for dp, _, fs in os.walk(BUILD) for f in fs if f.endswith('.gcda')]
exe = defaultdict(set); ins = defaultdict(set)


def one(g):
    r = subprocess.run(['gcov', '--json-format', '--stdout', '-o', os.path.dirname(g), g],
                       capture_output=True, text=True, cwd=os.path.dirname(g))
    out = []
    for doc in r.stdout.splitlines():
        if not doc.startswith('{'):
            continue
        d = json.loads(doc)
        cwd = d.get('current_working_directory', '')
        for f in d.get('files', []):
            src = f['file'] if os.path.isabs(f['file']) else os.path.join(cwd, f['file'])
            rp = rel(src)
            if rp is None:
                continue
            out.append((rp, [(l['line_number'], l['count']) for l in f['lines']]))
    return out


with ThreadPoolExecutor(12) as ex:
    for res in ex.map(one, gcdas):
        for f, ls in res:
            for n, c in ls:
                ins[f].add(n)
                if c > 0:
                    exe[f].add(n)

json.dump({f: sorted(v) for f, v in exe.items()}, open(os.path.join(WASH, 'executed_lines.json'), 'w'))
with open(os.path.join(WASH, 'executed_files.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['file', 'instrumented', 'executed'])
    for f in sorted(ins, key=lambda f: -len(exe[f])):
        if exe[f]:
            w.writerow([f, len(ins[f]), len(exe[f])])

# ---- mark the ledger ----
led = list(csv.DictReader(open(os.path.join(WASH, 'ledger.csv'))))
fields = list(led[0].keys()) + (['executed'] if 'executed' not in led[0] else [])
src_cache = {}


def lines(f):
    if f not in src_cache:
        src_cache[f] = open(os.path.join(ROOT, f), errors='replace').read().split('\n')
    return src_cache[f]


def knob_used(r):
    f = r['file']; m = re.search(r'cl::opt<[^>]+>\s*(\w+)', r['code'])
    var = m.group(1) if m else r['code'].split()[-1]
    E = exe.get(f, set())
    pat = re.compile(r'\b' + re.escape(var) + r'\b')
    for i, l in enumerate(lines(f), 1):
        if pat.search(l) and 'cl::opt' not in l and i in E:
            return True
    # used from another file (extern / header): any executed file mentioning it counts
    for g, E2 in exe.items():
        if g != f and g in TEXTS and pat.search(TEXTS[g]):
            if any(pat.search(x) and (j + 1) in E2 for j, x in enumerate(TEXTS[g].split('\n'))):
                return True
    return False


TEXTS = {}
for g in exe:
    p = os.path.join(ROOT, g)
    if os.path.exists(p) and p.endswith(('.cpp', '.h')):
        t = open(p, errors='replace').read()
        if 'extern' in t or g.endswith('.h') or True:
            TEXTS[g] = t


def tti_used(r):
    f = r['file']; L = lines(f); s = int(r['line']) - 1; d = 0; started = False; E = exe.get(f, set())
    for i in range(s, min(len(L), s + 400)):
        if (i + 1) in E and started:
            return True
        d += L[i].count('{') - L[i].count('}')
        started = started or '{' in L[i]
        if started and d <= 0:
            return (i + 1) in E
    return False


n = defaultdict(int)
for r in led:
    if r['kind'] == 'knob':
        u = knob_used(r)
    elif r['kind'] == 'tti':
        u = tti_used(r)
    else:
        u = int(r['line']) in exe.get(r['file'], set())
    r['executed'] = 'yes' if u else 'no'
    n[(r['kind'], r['executed'])] += 1
    # coverage never closes a row (owner 2026-12-06: not executed on N programs is no guarantee for program N+1);
    # it only sets the order. An `unreachable` row that executes here was proven wrongly: back to open.
    if u and r['status'] == 'unreachable':
        r['status'] = 'open'; r['why'] = f'unreachable proof refuted: executed in coverage {RUN}'
with open(os.path.join(WASH, 'ledger.csv'), 'w', newline='') as fh:
    w = csv.DictWriter(fh, fields); w.writeheader(); w.writerows(led)
print(f'gcda {len(gcdas)}  files executed {sum(1 for f in exe if exe[f])}  lines executed {sum(map(len, exe.values()))}')
for k in sorted(n):
    print(k, n[k])
