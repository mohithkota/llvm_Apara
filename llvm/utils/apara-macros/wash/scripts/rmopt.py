#!/usr/bin/env python3
"""rmopt.py Options.td NAME... -- remove TableGen option records 'def NAME'/'defm NAME' and aliases to them (APARA wash, 2026-12-07)."""
import re, sys
p = sys.argv[1]; names = sys.argv[2:]; s = open(p).read()
def drop_record(s, start):
    # record ends at the first ';' at bracket depth 0
    d = 0; k = start
    while True:
        c = s[k]
        if c in '<([{': d += 1
        elif c in '>)]}': d -= 1
        elif c == ';' and d <= 0: break
        elif c == '"':
            k = s.index('"', k + 1)
        k += 1
    e = k + 1
    if s[e:e+1] == '\n': e += 1
    return s[:start] + s[e:]
for n in names:
    m = re.search(r'^(def|defm) ' + n + r'\b', s, re.M)
    if not m: print('MISSING', n); continue
    s = drop_record(s, m.start())
    # generated names for BoolFOption defm X: fX / fno_X ; aliases point to them
    for tgt in [n, 'f' + n, 'fno_' + n]:
        while True:
            a = re.search(r'^def [^;\n]*\bAlias<' + tgt + r'>', s, re.M)
            if not a: break
            s = drop_record(s, a.start())
    print('removed', n)
open(p, 'w').write(s)
