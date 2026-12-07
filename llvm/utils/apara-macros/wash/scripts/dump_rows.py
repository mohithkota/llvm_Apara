#!/usr/bin/env python3
"""dump_rows.py REGEX -- print the executed non-S rows of files matching REGEX with their enclosing function (reading aid)."""
import csv, re, sys, os
P = re.compile(sys.argv[1]); allrows = '--all' in sys.argv
rows = [r for r in csv.DictReader(open('llvm/utils/apara-macros/wash/survey/values.csv'))
        if P.search(r['file']) and r['class'] != 'S?' and (allrows or r['executed'] == 'yes')]
cur = None; src = None
for r in rows:
    if r['file'] != cur:
        cur = r['file']; src = open(cur, errors='replace').read().split('\n'); print('##', cur)
    i = int(r['line']); fn = ''
    for j in range(i - 1, max(0, i - 400), -1):
        m = re.match(r'^[A-Za-z][\w:<>,\*&\s]*?\b([\w:~]+)\s*\(', src[j])
        if m and not src[j].startswith((' ', '\t')): fn = m.group(1); break
    print(f"{r['id']} {i} {r['class']} n={r['number']} [{fn}] {r['code'][:150]}")
