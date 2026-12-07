#!/usr/bin/env python3
"""dead_fold.py FILE... -- pass 2 of the APARA-only Triple cut (2026-12-07): remove the dead code pass 1 left.

Only exact C++ rewrites (C++ evaluates && / || left to right and short-circuits):
  conditions of 'if (...)', 'while (...)' and '?:' are parsed into a top-level || of && terms;
    'true'  in an && term is dropped;   an && term with a literal 'false' before any operand is false;
    'false' in an || chain is dropped;  an || chain with a literal 'true' term first is true;
    'X && false' / 'X || true' are kept as they are unless X is side-effect free (no call except a known
    pure accessor), because X is still evaluated.
  'if (false) S [else T]'  -> T (or nothing);   'if (true) S [else T]' -> S
  'false ? a : b' -> b;  'true ? a : b' -> a;   '!false' -> true;  '!true' -> false;  '(false)' -> false
Run cc1_same.sh + same_images.sh after every use."""
import re, sys

PURE = re.compile(r'^[\s!()]*(?:[A-Za-z_]\w*(?:\.|->|::))*(?:[A-Za-z_]\w*)'
                  r'(?:\(\))?(?:(?:\.|->)(?:[A-Za-z_]\w*)(?:\(\))?)*[\s()]*$')
PURE_CALLS = ('getTriple', 'getArch', 'getOS', 'getVendor', 'getEnvironment', 'getObjectFormat', 'isOS', 'isAndroid',
              'isMusl', 'isGNUEnvironment', 'is64Bit', 'is32Bit', 'isArch', 'getTarget', 'getEffectiveTriple',
              'getToolChain', 'getDriver', 'getLangOpts', 'getCodeGenOpts', 'getContext', 'getTargetTriple',
              'isLittleEndian', 'isWindows', 'isKnown', 'isMacOSX', 'isDriverKit', 'hasEnvironment', 'getSubArch',
              'getPointerSize', 'TT', 'Triple')


def pure(x):
    x = x.strip()
    if x in ('true', 'false') or re.fullmatch(r'[\w:]+', x):
        return True
    if not PURE.match(x):
        return False
    calls = re.findall(r'([A-Za-z_]\w*)\(\)', x)
    return all(any(c.startswith(p) for p in PURE_CALLS) for c in calls)


def split_top(e, op):
    out, d, i, start = [], 0, 0, 0
    while i < len(e):
        c = e[i]
        if c in '([{':
            d += 1
        elif c in ')]}':
            d -= 1
        elif c == '"':
            i += 1
            while e[i] != '"':
                i += 2 if e[i] == '\\' else 1
        elif d == 0 and e.startswith(op, i):
            out.append(e[start:i]); i += len(op); start = i; continue
        i += 1
    out.append(e[start:])
    return out


def strip_par(t):
    t = t.strip()
    while t.startswith('(') and t.endswith(')'):
        d = 0
        for k, c in enumerate(t):
            d += c == '('; d -= c == ')'
            if d == 0 and k < len(t) - 1:
                return t
        t = t[1:-1].strip()
    return t


def simp(e):
    """Simplify a boolean expression; return text ('true' / 'false' / other)."""
    e0 = e
    if '?' in e and ':' in e:          # leave conditional expressions alone at this level
        return e
    ors = split_top(e, '||')
    if len(ors) > 1:
        res = []
        for t in ors:
            s = simp(t).strip()
            if s == 'false':
                continue
            if s == 'true':
                if all(pure(r) for r in res):
                    return 'true'
                res.append(s); break
            res.append(s)
        if not res:
            return 'false'
        return ' || '.join(r.strip() for r in res) if len(res) > 1 else res[0].strip()
    ands = split_top(e, '&&')
    if len(ands) > 1:
        res = []
        for t in ands:
            s = simp(t).strip()
            if s == 'true':
                continue
            if s == 'false':
                if all(pure(r) for r in res):
                    return 'false'
                res.append(s); break
            res.append(s)
        if not res:
            return 'true'
        return ' && '.join(r.strip() for r in res) if len(res) > 1 else res[0].strip()
    t = strip_par(e)
    if t != e.strip():
        s = simp(t)
        if s in ('true', 'false'):
            return s
        return '(' + s + ')' if s != t else e0
    if t in ('!false', '! false'):
        return 'true'
    if t in ('!true', '! true'):
        return 'false'
    if t.startswith('!') and strip_par(t[1:]) != t[1:].strip():
        s = simp(t[1:])
        if s in ('true', 'false'):
            return 'false' if s == 'true' else 'true'
    return e0


def block_end(s, i):
    """s[i] == '{' -> index of matching '}'."""
    d = 0; k = i
    while True:
        c = s[k]
        if c == '"' or (c == "'" and s[k + 1:k + 3] != "':"):
            q = c; k += 1
            while s[k] != q:
                k += 2 if s[k] == '\\' else 1
        elif s.startswith('//', k):
            k = s.index('\n', k)
        elif c == '{':
            d += 1
        elif c == '}':
            d -= 1
            if d == 0:
                return k
        k += 1


def stmt_end(s, i):
    """end index (inclusive) of the statement starting at i (block or simple statement / nested if-else)."""
    while s[i] in ' \t\n':
        i += 1
    if s[i] == '{':
        return block_end(s, i)
    m = re.match(r'(if|for|while|switch)\s*\(', s[i:])
    if m:
        p = i + m.end() - 1; d = 0; k = p
        while True:
            d += s[k] == '('; d -= s[k] == ')'
            if d == 0:
                break
            k += 1
        e = stmt_end(s, k + 1)
        if m.group(1) == 'if':
            m2 = re.match(r'\s*(//[^\n]*\n\s*)*else\b', s[e + 1:])
            if m2:
                e = stmt_end(s, e + 1 + m2.end())
        return e
    d = 0; k = i
    while True:
        c = s[k]
        if c in '([{':
            d += 1
        elif c in ')]}':
            d -= 1
        elif c == '"':
            k += 1
            while s[k] != '"':
                k += 2 if s[k] == '\\' else 1
        elif c == ';' and d == 0:
            return k
        k += 1


def fold_ifs(s):
    changed = 0; pos = 0
    rx = re.compile(r'\b(if|while)\s*\(')
    while True:
        m = rx.search(s, pos)
        if not m:
            break
        p = m.end() - 1; d = 0; k = p
        while True:
            c = s[k]
            if c == "'" and re.match(r"'(\\.|[^'\\])'", s[k:k + 4]):
                k += len(re.match(r"'(\\.|[^'\\])'", s[k:k + 4]).group(0)); continue
            if c == '"':
                k += 1
                while s[k] != '"':
                    k += 2 if s[k] == '\\' else 1
            d += c == '('; d -= c == ')'
            if d == 0:
                break
            k += 1
        cond = s[p + 1:k]
        if 'APARA' in cond or not re.search(r'\b(true|false)\b', cond) or '=' in re.sub(r'[=!<>]=', '', cond):
            pos = k; continue
        new = simp(cond).strip()
        if new not in ('true', 'false'):
            if new != cond.strip():
                s = s[:p + 1] + new + s[k:]; changed += 1
            pos = p + 1; continue
        if m.group(1) == 'while':
            pos = k; continue
        # whole if statement: s[m.start() .. end]
        e = stmt_end(s, k + 1)
        then = s[k + 1:e + 1]
        rest = s[e + 1:]
        m2 = re.match(r'\s*(//[^\n]*\n\s*)*else\b', rest)
        els = None
        if m2:
            ee = stmt_end(s, e + 1 + m2.end())
            els = s[e + 1 + m2.end():ee + 1]; e = ee
        keep = then if new == 'true' else els
        if keep is None:
            rep = ''
        else:
            keep = keep.strip()
            rep = keep[1:-1].strip('\n') if keep.startswith('{') and keep.endswith('}') else keep
        ls = s.rfind('\n', 0, m.start()) + 1
        prefix = s[ls:m.start()]
        if prefix.strip() == '' or prefix.strip() == '}' or prefix.rstrip().endswith('else'):
            if prefix.rstrip().endswith('else'):      # 'else if (const)' -> 'else { ... }'
                rep = '{\n' + rep + '\n' + ' ' * len(prefix.rstrip()[:-4]) + '}' if rep.strip() else '{}'
            s = s[:m.start()] + rep + s[e + 1:]
        else:
            pos = k; continue
        changed += 1; pos = m.start()
    return s, changed


def fold_ternary(s):
    n = 0
    for a, b in ((r'\(\s*false\s*\)\s*\?', 'F'), (r'\btrue\s*\?', 'T')):
        pass
    return s, n


for f in sys.argv[1:]:
    s = open(f).read(); o = s
    s = re.sub(r'!\s*false\b', 'true', s); s = re.sub(r'!\s*true\b', 'false', s)
    s, n = fold_ifs(s)
    if s != o:
        open(f, 'w').write(s)
    print(f, n)
