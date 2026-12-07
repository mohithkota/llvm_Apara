#!/usr/bin/env python3
"""kernel_lines.py -- which source lines belong to the kernel (fix 2026-12-06).

Bug fixed: the kernel was "lines between KERNEL BEGIN and KERNEL END" only. Code inlined from a helper function keeps
the helper's own line numbers (lines.txt `train:3.1.1`), which lie outside the markers, so the real work of programs
that call helpers from the kernel was not counted (m044: kernel 5,899 ticks reported, train() alone is 22,071).

Rule now: a line is kernel if it lies between the markers, OR inside the body of a function that is called between the
markers (transitively: functions called from such functions too). A function that is ALSO called outside the kernel
cannot be split without inline-site information (lines.txt has none); it is counted as kernel and reported in
`warnings`, so the reader sees it.

API: kernel_lines(src) -> (is_kernel_line(line) -> bool, info dict with kb, ke, funcs, warnings)
     func_ranges(src)  -> {name: (start_line, end_line)}  (start = definition line, the base of `name:offset`)
"""
import re, sys

def _strip(text):
    """blank out comments and string/char literals, keep line structure"""
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith('/*', i):
            j = text.find('*/', i + 2); j = n if j < 0 else j + 2
            out.append(re.sub(r'[^\n]', ' ', text[i:j])); i = j
        elif text.startswith('//', i):
            j = text.find('\n', i); j = n if j < 0 else j
            out.append(' ' * (j - i)); i = j
        elif c in '"\'':
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            out.append(c + ' ' * (min(j, n - 1) - i - 1) + c if j < n else text[i:]); i = j + 1
        else:
            out.append(c); i += 1
    return ''.join(out)

def func_ranges(src):
    t = _strip(open(src).read()); R = {}
    line_at = lambda pos: t.count('\n', 0, pos) + 1
    depth, i = 0, 0
    for m in re.finditer(r'[{}]|\b([A-Za-z_]\w*)\s*\(([^;{}()]|\([^;{}()]*\))*\)\s*\{', t):
        if m.start() < i: continue
        if m.group(0) == '{': depth += 1; continue
        if m.group(0) == '}': depth -= 1; continue
        name = m.group(1)
        if depth != 0 or name in ('if', 'for', 'while', 'switch', 'return', 'sizeof'):
            depth += 1; continue                                   # the '{' at the end of the match
        d, j = 1, m.end()                                          # match the body braces
        while j < len(t) and d:
            d += {'{': 1, '}': -1}.get(t[j], 0); j += 1
        R[name] = (line_at(m.start()), line_at(j - 1)); i = j
    return R

REFLIKE = re.compile(r'(^|_)(ref|reference|check|verify|golden|expect|oracle|init|setup|fill|gen|make_input)(_|\d|$)', re.I)

def kernel_lines(src, work=True):
    raw = open(src).read().split('\n'); t = _strip('\n'.join(raw)).split('\n')
    kb = next((i for i, l in enumerate(raw, 1) if 'KERNEL BEGIN' in l), 1)
    ke = next((i for i, l in enumerate(raw, 1) if 'KERNEL END' in l), len(raw))
    R = func_ranges(src)
    def calls(lo, hi, skip=None):
        found = set()
        for ln in range(lo, hi + 1):
            for f in R:
                if f != skip and re.search(r'\b' + re.escape(f) + r'\s*\(', t[ln - 1]) and R[f][0] != ln: found.add(f)
        return found
    K = set(); todo = list(calls(kb, ke))
    while todo:
        f = todo.pop()
        if f in K or f == 'main': continue
        K.add(f); todo += list(calls(*R[f], skip=f))
    # callers outside the kernel: lines of main outside the markers, and functions not in K
    out = set()
    if 'main' in R:
        out |= calls(R['main'][0], kb - 1) | calls(ke + 1, R['main'][1])
    for f in R:
        if f not in K and f != 'main': out |= calls(*R[f], skip=f)
    warn = [f'{f}() is called inside AND outside the kernel; counted as kernel (no inline-site info)' for f in sorted(K & out)]
    mode = 'markers + called helpers'
    spans = [(kb, ke)] + [R[f] for f in K]
    if work:
        # WORK mode: the marked region often also holds input setup, the program's own reference and its check loop.
        # If it calls work helpers (names not reference / check / setup like), the kernel is those helpers only.
        # only helpers called as a standalone statement `name(...);` ("do the work here"); a helper used inside an
        # expression (dg008 char_class, h047 clampi) means main's own loop is the work -> marker mode
        top = calls(kb, ke) - {'main'}
        stmt = {f for f in top if any(re.match(r'\s*' + re.escape(f) + r'\s*\([^;]*\)\s*;\s*$', t[ln - 1]) for ln in range(kb, ke + 1))}
        worktop = {f for f in stmt if not REFLIKE.search(f)}
        top = stmt
        if worktop:
            W = set(); todo = list(worktop)
            while todo:
                f = todo.pop()
                if f in W or f == 'main': continue
                W.add(f); todo += list(calls(*R[f], skip=f))
            spans = [R[f] for f in W]; mode = 'work helpers only: ' + ', '.join(sorted(worktop))
            excl = sorted(top - worktop)
            if excl: warn.append('left out of the kernel (reference / check / setup by name): ' + ', '.join(excl))
            warn.append('main lines between the markers left out (setup / check loops)')
            K = W
    return (lambda ln: any(a <= ln <= b for a, b in spans)), dict(kb=kb, ke=ke, mode=mode, funcs=sorted(K), warnings=warn,
                                                                  ranges={f: R[f] for f in K}, spans=spans)

def block_status(run, src, work=True):
    """label -> True (kernel) / False / None (only macro code ap_*: caller inherits the previous block's status).

    PREFERRED (name-free): lines.txt written with -apara-line-map-inline carries the call-site chain of every location,
    innermost first (`train:3.1.1@main:12.0`). A location is kernel when its OUTERMOST call site in main lies between
    the markers -- any helper names, any nesting, helpers called from several places all work.
    WORK mode (old agent-written sets only, name-based stopgap): additionally the chain must pass through a work helper
    (not init / reference / check by name), so the program's own reference does not count.
    FALLBACK (lines.txt without chains): absolute lines vs kernel_lines() (markers + statically called helpers).
    A block is kernel when at least half of its known locations are kernel."""
    import os
    isk, info = kernel_lines(src, work); R = func_ranges(src); st = {}
    kb, ke = info['kb'], info['ke']; workf = set(info['funcs']) if info['mode'].startswith('work') else None
    chains = False
    for l in open(os.path.join(run, 'lines.txt')):
        p = l.rstrip('\n').split('\t'); votes = []; macro = 0
        for x in p[2:]:
            parts = x.split('@')
            if len(parts) > 1: chains = True
            fns = [y.split(':', 1)[0] for y in parts]
            if fns[0].startswith('ap_') and len(parts) == 1: macro += 1; continue
            ofn, orest = parts[-1].split(':', 1)
            if ofn not in R: continue
            oline = R[ofn][0] + int(orest.split('.')[0])
            if len(parts) > 1 or ofn == 'main':
                k = ofn == 'main' and kb <= oline <= ke              # call site (or main's own line) between markers
                if k and workf is not None: k = any(f in workf for f in fns)
            else:                                                 # not inlined: static rule
                fn, rest = parts[0].split(':', 1)
                k = isk(R[fn][0] + int(rest.split('.')[0])) if fn in R else False
            votes.append(k)
        if votes: st[p[0]] = 2 * sum(votes) >= len(votes)
        elif macro: st[p[0]] = None
    info['line_map'] = 'inline chains (name-free)' if chains else 'flat (static call-site fallback)'
    return st, info

if __name__ == '__main__':
    f, info = kernel_lines(sys.argv[1], work='--markers' not in sys.argv)
    print(info)

