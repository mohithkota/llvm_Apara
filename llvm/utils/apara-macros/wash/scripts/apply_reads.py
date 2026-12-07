#!/usr/bin/env python3
"""apply_reads.py -- apply the reading verdicts (survey/reads/*.tsv) to survey/values.csv -> survey/values_read.csv.
Rule priority: exact file + listed lines > exact file + all > regex (^...) + listed > regex + all (later file wins ties)."""
import csv, glob, re, os
from collections import Counter
W = 'llvm/utils/apara-macros/wash/survey'
rules = []
for fn in sorted(glob.glob(f'{W}/reads/*.tsv')):
    for l in open(fn):
        if not l.strip() or l.startswith('#'): continue
        p = l.rstrip('\n').split('\t')
        f, ls, c, note = p[0], p[1], p[2], p[3] if len(p) > 3 else ''
        S = None
        if ls != 'all':
            S = set()
            for part in ls.split(','):
                a, _, b = part.partition('-'); S |= set(range(int(a), int(b or a) + 1))
        rx = re.compile(f) if f.startswith('^') else None
        rules.append(((0 if rx else 2) + (1 if S else 0), f, rx, S, c, note, os.path.basename(fn)))
rules.sort(key=lambda r: r[0])
byfile = {}
for r in rules:
    if not r[2]: byfile.setdefault(r[1], []).append(r)
rx_rules = [r for r in rules if r[2]]
cnt = Counter(); out = open(f'{W}/values_read.csv', 'w', newline='')
w = None
for row in csv.DictReader(open(f'{W}/values.csv')):
    if w is None:
        w = csv.DictWriter(out, list(row.keys()) + ['note', 'reads_file', 'level']); w.writeheader()
    i = int(row['line']); best = None
    for r in rx_rules + byfile.get(row['file'], []):
        if (r[2] and not r[2].search(row['file'])) or (r[3] is not None and i not in r[3]): continue
        if best is None or r[0] >= best[0]: best = r
    if best:
        row['read'], row['note'], row['reads_file'] = best[4], best[5], best[6]
        row['level'] = ['dir', 'dir-lines', 'file', 'line'][best[0]]
    else:
        row['note'] = row['reads_file'] = row['level'] = ''
    w.writerow(row); cnt[(row['executed'], row['read'] or 'unread', row['class'] if not row['read'] else '')] += 1
out.close()
ex = Counter(); allc = Counter()
for (e, r, c), n in cnt.items():
    allc[r] += n
    if e == 'yes' and (r != 'unread' or c != 'S?'): ex[r] += n
print('executed non-S rows by verdict:', dict(ex)); print('all rows by verdict:', dict(allc))
