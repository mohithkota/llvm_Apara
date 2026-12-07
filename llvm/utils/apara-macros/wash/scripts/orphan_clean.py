#!/usr/bin/env python3
import sys; sys.exit("RETIRED 2026-12-07: unsafe (macro ends, cut block openers). Do not use; see STATUS.md")
"""orphan_clean.py FILE... -- remove statements made unreachable inside switch bodies (APARA wash, 2026-12-07).
A statement at indentation X that directly follows an unconditional 'break;' / 'return ...;' / 'continue;' /
'llvm_unreachable(...);' at the same indentation X, before the next case/default label or closing brace, can never
run (C++: control leaves the switch arm). Such runs of lines are deleted. Labels, braces and lower-indented lines
end a run. Exact: deleting unreachable code changes nothing that runs."""
import re, sys
JUMP = re.compile(r'^(break;|continue;|return\b.*;|llvm_unreachable\(.*\);)\s*(//.*)?$')
LABEL = re.compile(r'^(case\b.*:|default\s*:|[A-Za-z_]\w*:\s*(//.*)?$)')   # goto labels end a run too
def ind(l): return len(l) - len(l.lstrip())
for f in sys.argv[1:]:
    L = open(f).read().split('\n'); out = []; i = 0; n = 0
    while i < len(L):
        out.append(L[i]); t = L[i].strip()
        prevline = next((x for x in reversed(L[:i]) if x.strip()), '')
        if JUMP.match(t) and not t.endswith('\\') and not prevline.rstrip().endswith('\\'):  # last line of a #define is not a jump
            X = ind(L[i]); j = i + 1
            while j < len(L):
                u = L[j].strip()
                if u == '':
                    j += 1; continue
                if ind(L[j]) < X or LABEL.match(u) or u.startswith('}') or u.startswith('#'):
                    break
                if ind(L[j]) == X and (u.startswith('//')):
                    # comment directly after a jump: keep only if the next code line is a label / brace
                    pass
                j += 1
            seg = [l for l in L[i + 1:j] if l.strip() and not l.strip().startswith('//')]
            if seg and all(ind(l) >= X for l in L[i + 1:j] if l.strip()):
                # only drop if the run starts at the same indentation (a sibling statement)
                first = next(l for l in L[i + 1:j] if l.strip())
                if ind(first) == X and not first.strip().startswith('//'):
                    n += len(seg); i = j; continue
        i += 1
    if n:
        open(f, 'w').write('\n'.join(out))
    print(f, n)
