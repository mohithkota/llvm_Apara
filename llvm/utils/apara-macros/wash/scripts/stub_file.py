#!/usr/bin/env python3
"""stub_file.py FILE CLASSPREFIX MESSAGE -- APARA wash (2026-12-07): replace a source file by stubs.
Keeps the #include lines and every top-level (column 0) out-of-line definition 'Ret CLASSPREFIX...::Name(args) {...}'
with its exact signature; each body becomes 'llvm_unreachable(MESSAGE)'. Everything else (static helpers, anonymous
namespaces, local classes) is dropped. For files whose code can no longer be reached (removed language modes)."""
import re, sys
f, cls, msg = sys.argv[1], sys.argv[2], sys.argv[3]
s = open(f).read()
def skip_ws_comments(i):
    return i
out = [l for l in s.split('\n') if l.startswith('#include') or l.startswith('using namespace')]
stubs = []; depth = 0; i = 0; n = len(s); start = 0
# walk top-level, tracking braces outside strings/comments
def scan_block(i):
    d = 0
    while i < n:
        c = s[i]
        if s.startswith('//', i): i = s.index('\n', i)
        elif s.startswith('/*', i): i = s.index('*/', i) + 1
        elif c == '"' or c == "'":
            q = c; i += 1
            while s[i] != q:
                if s[i] == '\\': i += 1
                i += 1
        elif c == '{': d += 1
        elif c == '}':
            d -= 1
            if d == 0: return i
        i += 1
    raise SystemExit('unbalanced')
pat = re.compile(r'^([A-Za-z_][^;{}()#]*?\b' + re.escape(cls) + r'(?:::\w+)*::~?\w+)\(', re.M)
pos = 0
while True:
    m = pat.search(s, pos)
    if not m: break
    # find the '{' that starts the body (after the parameter list and qualifiers)
    j = m.end() - 1; d = 0
    while True:
        if s[j] == '(': d += 1
        elif s[j] == ')':
            d -= 1
            if d == 0: break
        j += 1
    k = j + 1
    while s[k] not in '{;': k += 1
    if s[k] == ';': pos = k; continue
    sig = s[m.start():k].rstrip()
    # constructors with initializer lists: drop the ': init...' part
    if re.search(r'\)\s*:', sig) and '::' in sig.split('(')[0]:
        sig = sig[:sig.index(')', len(sig.split('(')[0])) + 1] if False else re.sub(r'\)\s*:[\s\S]*$', ')', sig)
    end = scan_block(k)
    stubs.append(sig + ' {\n  llvm_unreachable("' + msg + '");\n}\n')
    pos = end + 1
hdr = '// APARA wash (2026-12-07): ' + msg + '. Only the entry points remain, as stubs.\n'
open(f, 'w').write(hdr + '\n'.join(out) + '\n\n' + '\n'.join(stubs))
print(f, len(stubs), 'stubs')
