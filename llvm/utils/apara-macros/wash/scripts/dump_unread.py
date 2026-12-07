#!/usr/bin/env python3
"""dump_unread.py REGEX -- unread non-S rows (after apply_reads) of files matching REGEX, compact, with function and exec flag."""
import csv, re, sys
P = re.compile(sys.argv[1]); skipsv = '--nosv' in sys.argv
cur = None; src = None
for r in csv.DictReader(open('llvm/utils/apara-macros/wash/survey/values_read.csv')):
    if not P.search(r['file']) or r['read'] or r['class'] == 'S?': continue
    if skipsv and re.search(r'Small(Vector|PtrSet|Set|DenseMap|String|DenseSet|BitVector)<', r['code']) and r['class'] == 'C?': continue
    if r['file'] != cur:
        cur = r['file']; src = open(cur, errors='replace').read().split('\n'); print('##', cur)
    i = int(r['line']); fn = ''
    for j in range(i - 1, max(0, i - 600), -1):
        m = re.match(r'^[A-Za-z][\w:<>,\*&\s]*?\b([\w:~]+)\s*\(', src[j])
        if m and not src[j].startswith((' ', '\t')): fn = m.group(1).split('::')[-1]; break
    print(f"{i}{'*' if r['executed']=='yes' else ''} {r['number']} [{fn}] {r['code'][:130]}")
