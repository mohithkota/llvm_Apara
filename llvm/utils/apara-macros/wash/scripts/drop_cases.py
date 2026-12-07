#!/usr/bin/env python3
"""drop_cases.py FILE REGEX -- remove switch cases whose labels match REGEX (APARA wash), brace-aware.
A group of consecutive case labels that ALL match is removed with its body: the body ends at the first line, at
brace depth 0 relative to the group, that is a case/default label at the group's indentation or a closing brace
that would leave the switch. Mixed groups lose only the matching labels."""
import re, sys
f, rx = sys.argv[1], re.compile(sys.argv[2])
L = open(f).read().split('\n')
lab = re.compile(r'^(\s*)(case [^;]*?|default)\s*:(?!:)\s*(\{)?\s*(//.*)?$')
anylab = re.compile(r'^(\s*)(case [^;]*?[^:]|default)\s*:(?!:)')   # any label, also 'case X: return Y;'
def ind(s): return len(s) - len(s.lstrip())
def braces(s):
    s = re.sub(r'"(?:[^"\\]|\\.)*"', '""', re.sub(r"'(?:[^'\\]|\\.)'", "''", s.split('//')[0]))
    return s.count('{') - s.count('}')
out = []; i = 0; groups = labels = 0
while i < len(L):
    m = lab.match(L[i])
    if not m or not m.group(2).startswith('case'):
        out.append(L[i]); i += 1; continue
    base = ind(L[i]); j = i; grp = []
    while j < len(L):
        mj = lab.match(L[j])
        if not (mj and ind(L[j]) == base and mj.group(2).startswith('case')): break
        grp.append(j); j += 1
        if mj.group(3): break           # label opens a block: body follows
    hits = [k for k in grp if rx.search(L[k])]
    if not hits:
        out.extend(L[i:j]); i = j; continue
    if len(hits) < len(grp):
        if lab.match(L[grp[-1]]).group(3) and grp[-1] in hits:   # keep a '{' on a surviving label
            keep = [k for k in grp if k not in hits]
            out.extend(L[k] for k in keep[:-1]); out.append(L[keep[-1]].rstrip() + ' {')
        else:
            out.extend(L[k] for k in grp if k not in hits)
        labels += len(hits); i = j; continue
    depth = sum(braces(L[k]) for k in grp); k = j
    while k < len(L):
        s = L[k]
        if depth == 0 and s.strip():
            mk = anylab.match(s)
            if (mk and ind(s) == base) or (s.lstrip().startswith('}') and ind(s) < base):
                break
        depth += braces(s); k += 1
        if depth < 0:  # closed the switch: back up
            k -= 1; break
    groups += 1; labels += len(grp); i = k
open(f, 'w').write('\n'.join(out))
print(f'{f}: groups removed {groups}, labels removed {labels}, remaining matches {sum(1 for l in out if rx.search(l))}')
