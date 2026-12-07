#!/usr/bin/env python3
"""cut.py -- brace-aware source surgery used for the APARA-only removal (2026-12-07).
  cut.py FILE body  "ANCHOR" "NEW BODY"   replace the {...} block that follows ANCHOR with { NEW BODY }
  cut.py FILE drop  "ANCHOR"              delete from the start of ANCHOR's line to the end of its {...} block (+ ';')
  cut.py FILE stmt  "ANCHOR" "REPLACEMENT"  replace from ANCHOR to the end of the following {...} block with REPLACEMENT
  cut.py FILE unwrap "ANCHOR" ["COMMENT"] ANCHOR = 'if (COND) {' that is always true for APARA: keep only the body
ANCHOR must occur exactly once."""
import sys
f, mode, anchor = sys.argv[1], sys.argv[2], sys.argv[3]
s = open(f).read()
n = s.count(anchor)
if n != 1: sys.exit(f'{f}: anchor found {n} times: {anchor!r}')
a = s.index(anchor)
i = s.index('{', a); d = 0; j = i
while True:
    c = s[j]
    if c == '{': d += 1
    elif c == '}':
        d -= 1
        if d == 0: break
    elif c == '"':
        j += 1
        while s[j] != '"': j += 2 if s[j] == '\\' else 1
    elif c == "'" and s[j+1:j+3] != "':":
        j += 1
        while s[j] != "'": j += 2 if s[j] == '\\' else 1
    elif s.startswith('//', j): j = s.index('\n', j) - 1
    j += 1
if mode == 'body':
    s = s[:i] + '{\n' + sys.argv[4] + '\n}' + s[j + 1:]
elif mode == 'drop':
    ls = s.rfind('\n', 0, a) + 1; e = j + 1
    if s[e:e + 1] == ';': e += 1
    s = s[:ls] + s[e:].lstrip('\n')
elif mode == 'stmt':
    s = s[:a] + sys.argv[4] + s[j + 1:]
elif mode == 'unwrap':   # 'if (COND) { BODY }' that is always true for APARA -> BODY (+ optional comment)
    s = s[:a] + (sys.argv[4] + '\n' if len(sys.argv) > 4 else '') + s[i + 1:j].strip('\n') + '\n' + s[j + 1:].lstrip(' ').lstrip('\n')
open(f, 'w').write(s)
