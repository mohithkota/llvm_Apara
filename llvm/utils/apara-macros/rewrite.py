#!/usr/bin/env python3
"""rewrite.py IN.c OUT.c [--rules R1] : REWRITE step of the apara-macros component (owner 2026-12-05). C -> C, text edits at
clang AST source ranges; every rule proves its conditions or leaves the C untouched. Prints one line per rewrite/refusal.

R1 DOT (v1): `for (T k = A; k < B; k++) acc += X[..k..] * Y[..k..];` (the loop's only statement), X / Y global arrays of
8- or 16-bit integers, same width and signedness, index stride +1 in k, neither array stored to inside the outermost
enclosing loop, acc an integer scalar. Becomes: L-lane groups (L = 8 bytes / 4 halfwords) as big-endian words built from
the elements (x = x<<w | elem; the -apara-word-gather pass turns that into aligned word loads), one $dot $accumulate per
group into a 64-bit sum, the original loop as tail for the last < L elements, then acc += sum (wrapping add, no UB).
Equal for every input: integer + is associative / commutative modulo 2^32; lanes are the same elements in the same lane
order in both words; $dot multiplies lanes as signed (vi) / unsigned (vu) of the element width = C's promotion of the
narrow elements; products are exact in 64 bits; the final add wraps like a 32-bit int (C overflow would be UB anyway)."""
import json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from find_dot import ast, strip, qual, elem_bits, base_name, stride, loop_var, const, mentions

SIGNED = {'signed char': True, 'char': True, 'int8_t': True, 'short': True, 'int16_t': True,
          'unsigned char': False, 'uint8_t': False, 'unsigned short': False, 'uint16_t': False}


def off(n, end=False):
    r = n.get('range', {}); x = r.get('end' if end else 'begin', {})
    x = x.get('spellingLoc', x) if 'offset' not in x else x
    return x.get('offset'), x.get('tokLen', 0)


def walk(n, f, loops=()):
    if not isinstance(n, dict): return
    if n.get('kind') == 'ForStmt': loops = loops + (n,)
    f(n, loops)
    for c in n.get('inner', []): walk(c, f, loops)


def globals_of(a):
    return {d['name'] for d in a.get('inner', []) if d.get('kind') == 'VarDecl' and not d.get('loc', {}).get('includedFrom')}


def stores(n):
    w = set()
    def f(x, _):
        if x.get('kind') in ('BinaryOperator', 'CompoundAssignOperator') and x.get('opcode') in \
                ('=', '+=', '-=', '*=', '/=', '&=', '|=', '^=', '<<=', '>>=', '%='):
            l = strip(x['inner'][0])
            if l.get('kind') == 'ArraySubscriptExpr': w.add(base_name(l))
        if x.get('kind') == 'UnaryOperator' and x.get('opcode') in ('++', '--'):
            l = strip(x['inner'][0])
            if l.get('kind') == 'ArraySubscriptExpr': w.add(base_name(l))
        if x.get('kind') == 'CallExpr': w.add('*call*')
    walk(n, f)
    return w


def elem_type(sub):
    t = sub.get('type', {}); q = t.get('qualType', '').replace('const ', '').strip()
    d = t.get('desugaredQualType', q).replace('const ', '').strip()
    return d if d in SIGNED else q


def r1_dot(src, a, edits, log):
    G = globals_of(a); n_id = [0]
    def f(fs, loops):
        if fs.get('kind') != 'ForStmt': return
        ch = fs.get('inner', [])
        if len(ch) < 5: return
        body = ch[4]
        if body.get('kind') == 'CompoundStmt':
            if len(body.get('inner', [])) != 1: return
            body = body['inner'][0]
        if body.get('kind') != 'CompoundAssignOperator' or body.get('opcode') != '+=': return
        acc, mul = strip(body['inner'][0]), strip(body['inner'][1])
        if acc.get('kind') != 'DeclRefExpr' or mul.get('kind') != 'BinaryOperator' or mul.get('opcode') != '*': return
        ops = [strip(c) for c in mul['inner']]
        if not all(o.get('kind') == 'ArraySubscriptExpr' for o in ops): return
        line = fs.get('range', {}).get('begin', {}).get('line')
        k = loop_var(fs)
        why = []
        bits = [elem_bits(o) for o in ops]; ty = [elem_type(o) for o in ops]
        if not all(bits) or bits[0] != bits[1]: why.append(f'widths {bits}')
        if ty[0] in SIGNED and ty[1] in SIGNED and SIGNED[ty[0]] != SIGNED[ty[1]]: why.append(f'mixed sign {ty}')
        if not all(t in SIGNED for t in ty): why.append(f'types {ty}')
        names = [base_name(o) for o in ops]
        if not all(x in G for x in names): why.append(f'not globals {names}')
        if any(stride(o['inner'][1], k) != 1 for o in ops): why.append('stride != 1')
        # loop shape: k = A; k < B; k++
        init, cond, inc = ch[0], ch[2], ch[3]
        if not (cond.get('kind') == 'BinaryOperator' and cond.get('opcode') == '<' and
                strip(cond['inner'][0]).get('referencedDecl', {}).get('name') == k): why.append('cond not k < B')
        if not (inc.get('kind') == 'UnaryOperator' and inc.get('opcode') == '++'): why.append('inc not ++')
        outer = loops[0]
        st = stores(outer)
        if set(names) & st: why.append(f'arrays stored in the nest {sorted(set(names) & st)}')
        if '*call*' in st: why.append('call in the nest')
        if qual(acc) not in ('int', 'int32_t', 'unsigned int', 'uint32_t', 'long', 'long long', 'int64_t'):
            why.append(f'acc type {qual(acc)}')
        if why:
            log.append(f'R1 DOT line {line}: REFUSED ({"; ".join(why)})'); return
        b0, _ = off(fs); e0, tl = off(fs, True)
        txt = lambda n: src[off(n)[0]: off(n, True)[0] + off(n, True)[1]]
        A = txt(init); Bb = txt(strip(cond['inner'][1])) if False else src[off(cond['inner'][1])[0]: off(cond['inner'][1], True)[0] + off(cond['inner'][1], True)[1]]
        accn = acc['referencedDecl']['name']
        w = bits[0]; L = 64 // w; sg = 'i' if SIGNED[ty[0]] else 'u'; ut = 'uint8_t' if w == 8 else 'uint16_t'
        n_id[0] += 1; s = f'__d{n_id[0]}'; b = f'__b{n_id[0]}'
        opx = [re.sub(rf'\b{re.escape(k)}\b', f'({k} + {b})', txt(o)) for o in ops]
        ktype = qual(strip(cond['inner'][0]))
        # init text may be "int k = 0" or "k = 0"
        new = (f'{{ /* apara-macros R1 DOT: {L} x {w}-bit lanes -> $dot $accumulate */\n'
               f'        long long {s} = 0; {A};\n'
               f'        for (; {k} <= ({Bb}) - {L}; {k} += {L}) {{\n'
               f'            unsigned long long {s}x = 0, {s}y = 0;\n'
               f'            for (int {b} = 0; {b} < {L}; {b}++) {{ {s}x = ({s}x << {w}) | ({ut}){opx[0]}; '
               f'{s}y = ({s}y << {w}) | ({ut}){opx[1]}; }}\n'
               f'            {s} = __dot_acc_v{sg}{w}({s}, (long long){s}x, (long long){s}y);\n'
               f'        }}\n'
               f'        for (; {k} < ({Bb}); {k}++) {txt(body)};\n'
               f'        {accn} = ({qual(acc)})((unsigned long long){accn} + (unsigned long long){s});\n'
               f'    }}')
        # the original init declares k in the for: our block declares it with the same text -> same scope rules
        edits.append((b0, e0 + tl, new)); log.append(f'R1 DOT line {line}: REWRITTEN ({L} x {sg}{w}, arrays {names})')
    walk_fn(a, f)


def affine_terms(idx, vars_):
    """idx = sum c_v * v + rest(no loop vars) -> ({v: c}, ok). c must be integer literals."""
    n = strip(idx); k = n.get('kind')
    if k == 'DeclRefExpr':
        nm = n.get('referencedDecl', {}).get('name')
        return ({nm: 1} if nm in vars_ else {}), True
    if k == 'IntegerLiteral':
        return {}, True
    if k == 'BinaryOperator' and n['opcode'] in ('+', '-'):
        a, oa = affine_terms(n['inner'][0], vars_); b, ob = affine_terms(n['inner'][1], vars_)
        sg = 1 if n['opcode'] == '+' else -1
        for v, c in b.items(): a[v] = a.get(v, 0) + sg * c
        return a, oa and ob
    if k == 'BinaryOperator' and n['opcode'] == '*':
        x, y = n['inner']
        for p, q in ((x, y), (y, x)):
            cq = const(q)
            if cq is not None:
                t, o = affine_terms(p, vars_)
                return {v: c * cq for v, c in t.items()}, o
        tx, ox = affine_terms(x, vars_); ty, oy = affine_terms(y, vars_)
        return {}, ox and oy and not tx and not ty
    if k == 'ArraySubscriptExpr' or k == 'CallExpr':
        return {}, not any(mentions(n, v) for v in vars_)
    return {}, not any(mentions(n, v) for v in vars_)


def for_parts(fs):
    """(var, lo_const, hi_node, cond_op) of `for (T v = lo; v < hi; v++)` or None."""
    ch = fs.get('inner', [])
    if len(ch) < 5: return None
    v = loop_var(fs); init, cond, inc = ch[0], ch[2], ch[3]
    lo = None
    for c in [init] + (init.get('inner', []) if init else []):
        if c.get('kind') == 'VarDecl' and c.get('inner'): lo = const(c['inner'][0])
        if c.get('kind') == 'BinaryOperator' and c.get('opcode') == '=': lo = const(c['inner'][1])
    if not (cond and cond.get('kind') == 'BinaryOperator' and cond.get('opcode') == '<' and
            strip(cond['inner'][0]).get('referencedDecl', {}).get('name') == v): return None
    if not (inc and inc.get('kind') == 'UnaryOperator' and inc.get('opcode') == '++'): return None
    return v, lo, cond['inner'][1]


def array_len(a, name):
    for d in a.get('inner', []):
        if d.get('kind') == 'VarDecl' and d.get('name') == name:
            m = re.search(r'\[(\d+)\]', d.get('type', {}).get('desugaredQualType', d.get('type', {}).get('qualType', '')))
            if m and d.get('type', {}).get('qualType', '').count('[') == 1: return int(m.group(1))
    return None


def assigned_names(n):
    w = set()
    def f(x, _):
        if x.get('kind') in ('BinaryOperator', 'CompoundAssignOperator') and x.get('opcode', '').endswith('=') \
                and x.get('opcode') not in ('==', '!=', '<=', '>='):
            l = strip(x['inner'][0])
            if l.get('kind') == 'DeclRefExpr': w.add(l['referencedDecl'].get('name'))
        if x.get('kind') == 'UnaryOperator' and x.get('opcode') in ('++', '--'):
            l = strip(x['inner'][0])
            if l.get('kind') == 'DeclRefExpr': w.add(l['referencedDecl'].get('name'))
    walk(n, f)
    return w


def cfold(n):
    """integer value of a constant expression (literals, + - * and / of positives, casts, parens; macros already
    expanded in the AST), else None."""
    n = strip(n); k = n.get('kind')
    if k == 'IntegerLiteral': return int(n['value'])
    if k == 'BinaryOperator' and n.get('opcode') in ('+', '-', '*', '/'):
        a, b = cfold(n['inner'][0]), cfold(n['inner'][1])
        if a is None or b is None: return None
        op = n['opcode']
        if op == '/': return a // b if a >= 0 and b > 0 else None
        return a + b if op == '+' else a - b if op == '-' else a * b
    return None


class NoText(Exception):
    pass


def src_text(src, n):
    """source text of node n as written at its USE (fix 2026-12-05, c029: a bound `OH * OH` was cut from the macro
    definition and read '8'). Constants -> their value; a plain range -> its slice; an endpoint inside an object-like
    macro -> the macro name at the use; anything else (function-like macro at an end) -> NoText (the rule refuses)."""
    v = cfold(n)
    if v is not None: return str(v)
    r = n.get('range', {}); pos = []
    for side in ('begin', 'end'):
        x = r.get(side, {})
        if 'offset' not in x:
            x = x.get('expansionLoc', {})
            if 'offset' not in x or x.get('includedFrom') or x.get('isMacroArgExpansion'): raise NoText()
            o, t = x['offset'], x.get('tokLen', 0)
            if not re.fullmatch(r'[A-Za-z_]\w*', src[o:o + t]) or (side == 'end' and src[o + t:].lstrip().startswith('(')): raise NoText()
        pos.append((x['offset'], x.get('tokLen', 0)))
    (b, _), (e, t) = pos
    if e < b: raise NoText()
    return src[b: e + t]


def r1_pack(src, a, edits, log, parents_of):
    """R1 v2: packed copies + $dot for a CONSTANT-length dot loop whose operands are rows or columns
    X[c_u * u + s * k + rest] (u = one enclosing loop variable with lo 0, or none; s, c_u integer constants)."""
    G = globals_of(a); nid = [0]
    txt = lambda n: src_text(src, n)
    def f(fs, loops):
        try: return f0(fs, loops)
        except NoText: log.append(f'R1 PACK line {fs.get("range", {}).get("begin", {}).get("line")}: REFUSED (macro text)')
    def f0(fs, loops):
        if fs.get('kind') != 'ForStmt' or len(loops) < 2: return
        parts = for_parts(fs)
        ch = fs.get('inner', [])
        if len(ch) < 5: return
        body = ch[4]
        if body.get('kind') == 'CompoundStmt':
            if len(body.get('inner', [])) != 1: return
            body = body['inner'][0]
        if body.get('kind') != 'CompoundAssignOperator' or body.get('opcode') != '+=': return
        acc, mul = strip(body['inner'][0]), strip(body['inner'][1])
        if acc.get('kind') != 'DeclRefExpr' or mul.get('kind') != 'BinaryOperator' or mul.get('opcode') != '*': return
        ops = [strip(c) for c in mul['inner']]
        if not all(o.get('kind') == 'ArraySubscriptExpr' for o in ops): return
        line = fs.get('range', {}).get('begin', {}).get('line'); why = []
        if not parts: log.append(f'R1 PACK line {line}: REFUSED (loop not `for (k = c; k < B; k++)`)'); return
        k, klo, khi = parts; K = const(khi)
        if K is None or klo is None: why.append('trip count not constant')
        bits = [elem_bits(o) for o in ops]; ty = [elem_type(o) for o in ops]
        if not all(bits) or bits[0] != bits[1]: why.append(f'widths {bits}')
        if not all(t in SIGNED for t in ty) or SIGNED.get(ty[0]) != SIGNED.get(ty[1]): why.append(f'types {ty}')
        names = [base_name(o) for o in ops]
        if not all(x in G for x in names): why.append(f'not globals {names}')
        if any(strip(o['inner'][0]).get('kind') != 'DeclRefExpr' for o in ops): why.append('multi-dim subscript')
        outer = loops[0]
        if set(names) & stores(outer): why.append('array stored in the nest')
        if '*call*' in stores(outer): why.append('call in the nest')
        # only loops / blocks / declarations between the outermost loop and the dot loop (every element the packing
        # reads is read by the original too)
        path = parents_of.get(id(fs), [])
        i0 = next((i for i, p in enumerate(path) if p is outer), None)
        if i0 is None or any(p.get('kind') not in ('ForStmt', 'CompoundStmt') for p in path[i0:]): why.append('if/while on the path')
        lv = {}
        for L in loops[:-1]:
            fp = for_parts(L)
            if not fp: why.append('enclosing loop shape'); break
            lv[fp[0]] = fp
        if why: log.append(f'R1 PACK line {line}: REFUSED ({"; ".join(why)})'); return
        asg = assigned_names(outer)
        pk = []
        for o in ops:
            t, ok = affine_terms(o['inner'][1], set(lv) | {k})
            s_ = t.pop(k, 0)
            us = [u for u, c in t.items() if c]
            if not ok or s_ == 0 or len(us) > 1: why.append(f'index of {base_name(o)} not c*u + s*k'); continue
            u = us[0] if us else None
            if u and (lv[u][1] != 0): why.append(f'{u} does not start at 0'); continue
            hi = lv[u][2] if u else None
            if hi is not None and (set(re.findall(r'[A-Za-z_]\w*', txt(hi))) & asg): why.append(f'bound of {u} changes in the nest'); continue
            pk.append((o, u, t.get(u, 0), s_, hi))
        if why: log.append(f'R1 PACK line {line}: REFUSED ({"; ".join(why)})'); return
        w = bits[0]; L = 64 // w; NW = (K + L - 1) // L; sg = 'i' if SIGNED[ty[0]] else 'u'; ut = 'uint8_t' if w == 8 else 'uint16_t'
        nid[0] += 1; P = f'__ap{nid[0]}'
        pre = [f'/* apara-macros R1 PACK: {K}-element dot, {L} x {w}-bit lanes; packed word copies (read-only arrays), zero-padded to {NW * L} */']
        refs = []
        for j, (o, u, cu, s_, hi) in enumerate(pk):
            nm = base_name(o); N = array_len(a, nm)
            if u:
                Rc = const(hi)
                if Rc is None:
                    if not N or not cu: log.append(f'R1 PACK line {line}: REFUSED (row count of {nm} unknown)'); return
                    Rc = N // abs(cu) + 1
                ib = re.sub(rf'\b{re.escape(k)}\b', f'{P}k', re.sub(rf'\b{re.escape(u)}\b', f'{P}u', txt(o['inner'][1])))
                pre.append(f'static long long {P}_{j}[{Rc}][{NW}];')
                pre.append(f'for (int {P}u = 0; {P}u < ({txt(hi)}); {P}u++) for (int {P}w = 0; {P}w < {NW}; {P}w++) {{ '
                           f'unsigned long long {P}x = 0; for (int {P}b = 0; {P}b < {L}; {P}b++) {{ int {P}k = {P}w * {L} + {P}b + {klo}; '
                           f'{P}x = ({P}x << {w}) | ({P}k < {K} ? ({ut}){nm}[{ib}] : 0); }} {P}_{j}[{P}u][{P}w] = (long long){P}x; }}')
                refs.append(f'{P}_{j}[{u}][{P}w]')
            else:
                ib = re.sub(rf'\b{re.escape(k)}\b', f'{P}k', txt(o['inner'][1]))
                pre.append(f'static long long {P}_{j}[{NW}];')
                pre.append(f'for (int {P}w = 0; {P}w < {NW}; {P}w++) {{ unsigned long long {P}x = 0; for (int {P}b = 0; {P}b < {L}; {P}b++) {{ '
                           f'int {P}k = {P}w * {L} + {P}b + {klo}; {P}x = ({P}x << {w}) | ({P}k < {K} ? ({ut}){nm}[{ib}] : 0); }} '
                           f'{P}_{j}[{P}w] = (long long){P}x; }}')
                refs.append(f'{P}_{j}[{P}w]')
        accn = acc['referencedDecl']['name']
        new = (f'{{ long long {P}d = 0; for (int {P}w = 0; {P}w < {NW}; {P}w++) {P}d = __dot_acc_v{sg}{w}({P}d, {refs[0]}, {refs[1]}); '
               f'{accn} = ({qual(acc)})((unsigned long long){accn} + (unsigned long long){P}d); }}')
        b0 = off(fs)[0]; e0, tl = off(fs, True)
        o0 = off(outer)[0]
        edits.append((o0, o0, '\n    '.join(pre) + '\n    '))
        edits.append((b0, e0 + tl, new))
        log.append(f'R1 PACK line {line}: REWRITTEN ({K} x {sg}{w}, {NW} words, operands ' +
                   ', '.join(f'{base_name(o)}:{"row" if s_ == 1 else "col" if s_ > 1 else "back"}' for o, u, cu, s_, hi in pk) + ')')
    walk_fn(a, f)


def parent_map(a):
    m = {}
    def rec(n, path):
        if not isinstance(n, dict): return
        m[id(n)] = path
        for c in n.get('inner', []): rec(c, path + [n])
    rec(a, [])
    return m


def declared_in(n):
    d = set()
    def f(x, _):
        if x.get('kind') == 'VarDecl': d.add(x.get('name'))
    walk(n, f)
    return d


def r2_unroll(src, a, edits, log, parents_of, count=4):
    """R2 UNROLL (v1): the loop directly around a dot loop (acc += X[..k..] * Y[..k..], 8/16-bit, the R1 shapes, rewritten
    or not) gets `#pragma clang loop unroll_count(4)` when its iterations are independent: every scalar it assigns is
    declared inside its body (plus its own counter), it has no call, and the arrays it stores to are not read by the dot.
    Unrolling never changes the answer (LLVM keeps order and remainder); the rule only asks for it, so 4 independent
    $dot chains share the bundles (macro experiment 1.4: -35 %)."""
    done = set()
    def f(fs, loops):
        if fs.get('kind') != 'ForStmt' or len(loops) < 2: return
        ch = fs.get('inner', [])
        if len(ch) < 5: return
        body = ch[4]
        if body.get('kind') == 'CompoundStmt':
            if len(body.get('inner', [])) != 1: return
            body = body['inner'][0]
        if body.get('kind') != 'CompoundAssignOperator' or body.get('opcode') != '+=': return
        mul = strip(body['inner'][1])
        if mul.get('kind') != 'BinaryOperator' or mul.get('opcode') != '*': return
        ops = [strip(c) for c in mul['inner']]
        if not all(o.get('kind') == 'ArraySubscriptExpr' and elem_bits(o) for o in ops): return
        enc = loops[-2]
        if id(enc) in done: return
        done.add(id(enc))
        line = enc.get('range', {}).get('begin', {}).get('line'); why = []
        v = loop_var(enc)
        st = stores(enc)
        if '*call*' in st: why.append('call')
        if {base_name(o) for o in ops} & st: why.append('stores to a dot array')
        loose = assigned_names(enc) - declared_in(enc) - {v}
        if loose: why.append(f'carries {sorted(loose)}')
        # (tried 2026-12-05: allowing carried scalars -> dm006 12,650 -> 15,203 WORSE: runtime-length vectorised dot
        #  loop copied 4x with its remainder; kept strict)
        if src[max(0, off(enc)[0] - 200): off(enc)[0]].rstrip().endswith(')') and '#pragma' in src[max(0, off(enc)[0] - 200): off(enc)[0]].split('\n')[-2:][0]:
            why.append('already has a pragma')
        if why: log.append(f'R2 UNROLL line {line}: REFUSED ({"; ".join(why)})'); return
        edits.append((off(enc)[0], off(enc)[0], f'\n#pragma clang loop unroll_count({count})\n', 1))
        log.append(f'R2 UNROLL line {line}: x{count} (loop around the dot of line {fs.get("range", {}).get("begin", {}).get("line")})')
    walk_fn(a, f)


def decl_dims(a, name):
    for d in a.get('inner', []):
        if d.get('kind') == 'VarDecl' and d.get('name') == name:
            t = d.get('type', {}); q = t.get('desugaredQualType', t.get('qualType', ''))
            return [int(x) for x in re.findall(r'\[(\d+)\]', q)] or None
    return None


SAFE_K = ('DeclRefExpr', 'IntegerLiteral', 'BinaryOperator', 'ImplicitCastExpr', 'CStyleCastExpr', 'ParenExpr')


def pure_expr(n):
    """only variables, literals, + - * (no loads from arrays, no calls): value fixed while its variables are."""
    if n.get('kind') not in SAFE_K: return False
    if n.get('kind') == 'BinaryOperator' and n.get('opcode') not in ('+', '-', '*'): return False
    return all(pure_expr(c) for c in n.get('inner', []) if isinstance(c, dict))


def r1x_pack(src, a, edits, log, parents_of, runtime=True, need_col=False, tag='R1x'):
    """R1x (2026-12-05, after R1 v2 froze): R1 PACK widened to (a) 2-D global arrays X[e1][e2] (= flat X[e1*C + e2])
    and (b) a trip count K known only at run time (an expression of variables not assigned or declared in the nest).
    Packed copies are sized from the array lengths; a run-time check (K - lo <= KMAX words*lanes, rows <= packed rows)
    chooses the packed $dot path, else the ORIGINAL loop runs: equal for every input (same elements, same lane order,
    integer + modulo 2^n as in R1)."""
    G = globals_of(a); nid = [0]; versioned = set(); touched = set()
    txt = lambda n: src_text(src, n)
    def subs(o):
        """array subscript -> (name, [index nodes]) for X[e] or X[e1][e2] on a global array, else None."""
        b = strip(o['inner'][0])
        if b.get('kind') == 'DeclRefExpr': return b.get('referencedDecl', {}).get('name'), [o['inner'][1]]
        if b.get('kind') == 'ArraySubscriptExpr' and strip(b['inner'][0]).get('kind') == 'DeclRefExpr':
            return strip(b['inner'][0]).get('referencedDecl', {}).get('name'), [b['inner'][1], o['inner'][1]]
        return None
    def f(fs, loops):
        try: return f0(fs, loops)
        except NoText: log.append(f'{tag} PACK line {fs.get("range", {}).get("begin", {}).get("line")}: REFUSED (macro text)')
    def f0(fs, loops):
        if fs.get('kind') != 'ForStmt' or len(loops) < 2: return
        parts = for_parts(fs)
        ch = fs.get('inner', [])
        if len(ch) < 5: return
        body = ch[4]
        if body.get('kind') == 'CompoundStmt':
            if len(body.get('inner', [])) != 1: return
            body = body['inner'][0]
        if body.get('kind') != 'CompoundAssignOperator' or body.get('opcode') != '+=': return
        acc, mul = strip(body['inner'][0]), strip(body['inner'][1])
        if acc.get('kind') != 'DeclRefExpr' or mul.get('kind') != 'BinaryOperator' or mul.get('opcode') != '*': return
        ops = [strip(c) for c in mul['inner']]
        if not all(o.get('kind') == 'ArraySubscriptExpr' for o in ops): return
        line = fs.get('range', {}).get('begin', {}).get('line'); why = []
        if not parts: log.append(f'{tag} PACK line {line}: REFUSED (loop not `for (k = c; k < B; k++)`)'); return
        k, klo, khi = parts; K = cfold(khi)
        outer = loops[0]; asg = assigned_names(outer); dcl = declared_in(outer)
        if klo is None: why.append('start not constant')
        if K is None:
            if not runtime: why.append('trip count not constant')
            elif not pure_expr(khi) or set(re.findall(r'[A-Za-z_]\w*', txt(khi))) & (asg | dcl): why.append('trip count changes in the nest')
        bits = [elem_bits(o) for o in ops]; ty = [elem_type(o) for o in ops]
        if not all(bits) or bits[0] != bits[1]: why.append(f'widths {bits}')
        if not all(t in SIGNED for t in ty) or SIGNED.get(ty[0]) != SIGNED.get(ty[1]): why.append(f'types {ty}')
        sb = [subs(o) for o in ops]
        if not all(sb): why.append('subscript shape'); log.append(f'{tag} PACK line {line}: REFUSED ({"; ".join(why)})'); return
        names = [x[0] for x in sb]
        if not all(x in G for x in names): why.append(f'not globals {names}')
        dims = [decl_dims(a, x) for x in names]
        if not all(d and len(d) == len(x[1]) for d, x in zip(dims, sb)): why.append('array dims unknown')
        if set(names) & stores(outer): why.append('array stored in the nest')
        if '*call*' in stores(outer): why.append('call in the nest')
        path = parents_of.get(id(fs), [])
        i0 = next((i for i, p in enumerate(path) if p is outer), None)
        if i0 is None or any(p.get('kind') not in ('ForStmt', 'CompoundStmt') for p in path[i0:]): why.append('if/while on the path')
        lv = {}
        for L in loops[:-1]:
            fp = for_parts(L)
            if not fp: why.append('enclosing loop shape'); break
            lv[fp[0]] = fp
        if why: log.append(f'{tag} PACK line {line}: REFUSED ({"; ".join(why)})'); return
        pk = []
        for o, (nm, ix), d in zip(ops, sb, dims):
            t = {}; ok = True; kb = []; ub = []
            for j, e in enumerate(ix):
                tj, oj = affine_terms(e, set(lv) | {k}); ok = ok and oj
                mlt = d[1] if (len(ix) == 2 and j == 0) else 1
                for v, c in tj.items(): t[v] = t.get(v, 0) + c * mlt
                # in-bounds limits per subscript: c*v <= dim - 1 when v is the only loop variable growing it
                if tj.get(k): kb.append((d[j] - 1) // abs(tj[k]) + 1)
                for v, c in tj.items():
                    if v != k and c: ub.append((d[j] - 1) // abs(c) + 1)
            s_ = t.pop(k, 0)
            us = [u for u, c in t.items() if c]
            if not ok or s_ == 0 or len(us) > 1: why.append(f'index of {nm} not c*u + s*k'); continue
            u = us[0] if us else None
            if u and (lv[u][1] != 0): why.append(f'{u} does not start at 0'); continue
            # (fix 2026-12-05, rwR1c a08/b06: A[r*K + k] with r = i / N computed in the nest was taken as a fixed offset)
            iv = set(re.findall(r'[A-Za-z_]\w*', ' '.join(txt(e) for e in ix))) - {k, u} - {nm}
            if iv & (asg | dcl): why.append(f'index of {nm} uses {sorted(iv & (asg | dcl))} set in the nest'); continue
            hi = lv[u][2] if u else None
            if hi is not None and (not pure_expr(hi) or set(re.findall(r'[A-Za-z_]\w*', txt(hi))) & (asg | dcl)): why.append(f'bound of {u} changes in the nest'); continue
            N = 1
            for x in d: N *= x
            pk.append((o, nm, ix, u, t.get(u, 0), s_, hi, min(ub) if ub else N, min(kb) if kb else N))
        if why: log.append(f'{tag} PACK line {line}: REFUSED ({"; ".join(why)})'); return
        w = bits[0]; L = 64 // w; sg = 'i' if SIGNED[ty[0]] else 'u'; ut = 'uint8_t' if w == 8 else 'uint16_t'
        if K is not None:
            KM = K - klo; Kt = str(K)
        else:
            KM = min(KB for *_, KB in pk) - klo; Kt = f'({txt(khi)})'
            if KM < 1: log.append(f'{tag} PACK line {line}: REFUSED (no room)'); return
        NW = max(1, (KM + L - 1) // L)
        nid[0] += 1; P = f'__apx{nid[0]}'
        guard = [f'({Kt}) - {klo} <= {NW * L}'] if K is None else []
        pre = [f'/* apara-macros R1x PACK: dot of {Kt} - {klo} elements, {L} x {w}-bit lanes; packed word copies (read-only arrays), zero-padded; original loop if they do not fit */']
        fill = []; refs = []
        for j, (o, nm, ix, u, cu, s_, hi, N, KB) in enumerate(pk):
            sub = lambda e: re.sub(rf'\b{re.escape(k)}\b', f'{P}k', re.sub(rf'\b{re.escape(u)}\b', f'{P}u', txt(e)) if u else txt(e))
            el = nm + ''.join(f'[{sub(e)}]' for e in ix)
            word = (f'unsigned long long {P}x = 0; for (int {P}b = 0; {P}b < {L}; {P}b++) {{ int {P}k = {P}w * {L} + {P}b + {klo}; '
                    f'{P}x = ({P}x << {w}) | ({P}k < {Kt} ? ({ut}){el} : 0); }}')
            if u:
                Rc = cfold(hi)
                if Rc is None:
                    if not cu: log.append(f'{tag} PACK line {line}: REFUSED (row count of {nm} unknown)'); return
                    Rc = N; guard.append(f'({txt(hi)}) <= {Rc}')
                pre.append(f'static long long {P}_{j}[{Rc}][{NW}];')
                fill.append(f'for (int {P}u = 0; {P}u < ({txt(hi)}); {P}u++) for (int {P}w = 0; {P}w < @NW@; {P}w++) {{ {word} {P}_{j}[{P}u][{P}w] = (long long){P}x; }}')
                refs.append(f'{P}_{j}[{u}][{P}w]')
            else:
                pre.append(f'static long long {P}_{j}[{NW}];')
                fill.append(f'for (int {P}w = 0; {P}w < @NW@; {P}w++) {{ {word} {P}_{j}[{P}w] = (long long){P}x; }}')
                refs.append(f'{P}_{j}[{P}w]')
        if need_col:
            # R1c (2026-12-05, attribution on rwR1R2_20261205 + 100 earlier programs): packing paid on 15/15 loops with a
            # column operand (LLVM cannot vectorize a strided read; it already makes $dot for row x row) and lost on
            # 35/47 row-only loops -> act only with a column operand; the packed copy must not be larger than the data it
            # copies (sliding windows re-pack every element K times: no reuse; dm008 overflowed memory).
            if not any(s_ > 1 for (_, _, _, _, _, s_, _, _, _) in pk):
                log.append(f'{tag} PACK line {line}: REFUSED (no column operand: LLVM handles rows)'); return
            words = sum((cfold(hi) if hi is not None and cfold(hi) is not None else N) * NW if u else NW
                        for (_, _, _, u, _, _, hi, N, _) in pk)
            srcn = 0
            for (_, nm, _, _, _, _, _, _, _) in pk:
                n_ = 1
                for x in decl_dims(a, nm): n_ *= x
                srcn += n_
            if words > srcn:
                log.append(f'{tag} PACK line {line}: REFUSED (packed copy {words} words > {srcn} source elements)'); return
        okx = ' && '.join(f'({g})' for g in guard) if guard else '1'
        if K is not None:
            # constant K: the word count is a literal so LLVM fully unrolls the $dot loop (h010 5,654 with a variable count)
            pre.append(f'int {P}ok = {okx};')
            nwx = str(NW)
        else:
            pre.append(f'int {P}ok = {okx}; int {P}nw = {P}ok && ({Kt}) > {klo} ? (({Kt}) - {klo} + {L - 1}) / {L} : 0;')
            nwx = f'{P}nw'
        pre.append(f'if ({P}ok) {{ ' + ' '.join(fill).replace('@NW@', nwx) + ' }')
        accn = acc['referencedDecl']['name']
        dot = (f'{{ long long {P}d = 0; for (int {P}w = 0; {P}w < {nwx}; {P}w++) {P}d = __dot_acc_v{sg}{w}({P}d, {refs[0]}, {refs[1]}); '
               f'{accn} = ({qual(acc)})((unsigned long long){accn} + (unsigned long long){P}d); }}')
        b0 = off(fs)[0]; e0, tl = off(fs, True)
        o0 = off(outer)[0]; oe, otl = off(outer, True); oend = oe + otl
        if src[oend:oend + 1] == ';': oend += 1
        # one rewrite per nest when versioned; never two edits inside a versioned nest
        if id(outer) in versioned or (guard and id(outer) in touched):
            log.append(f'{tag} PACK line {line}: REFUSED (second dot in a {"versioned " if id(outer) in versioned else ""}nest)'); return
        if not guard:
            edits.append((o0, o0, '\n    '.join(pre) + '\n    '))
            edits.append((b0, e0 + tl, dot))
            touched.add(id(outer))
        else:
            # (fix 2026-12-05, h010 5,650 vs 2,247: `if (ok) dot else loop` inside the nest kept the original loop in the
            # hot body) -> version the whole nest once: if (ok) { nest with $dot } else { original nest }
            orig = src[o0:oend]
            fast = src[o0:b0] + dot + src[e0 + tl:oend]
            edits.append((o0, oend, '\n    '.join(pre) + f'\n    if ({P}ok) {{\n    {fast}\n    }} else {{\n    {orig}\n    }}'))
            versioned.add(id(outer)); touched.add(id(outer))
        log.append(f'{tag} PACK line {line}: REWRITTEN ({Kt}-{klo} x {sg}{w}, max {NW} words, guard {"yes" if guard else "no"}, operands ' +
                   ', '.join(f'{nm}{"2d" if len(ix) == 2 else ""}:{"row" if s_ == 1 else "col" if s_ > 1 else "back"}' for o, nm, ix, u, cu, s_, hi, N, KB in pk) + ')')
    walk_fn(a, f)


def walk_fn(a, f):
    for fn in a.get('inner', []):
        if fn.get('kind') == 'FunctionDecl' and 'inner' in fn and not fn.get('loc', {}).get('includedFrom'):
            walk(fn, f)


def main():
    src_p, out_p = sys.argv[1], sys.argv[2]
    rules = sys.argv[sys.argv.index('--rules') + 1].split(',') if '--rules' in sys.argv else ['R1']
    src = open(src_p).read(); a = ast(src_p); edits = []; log = []
    if not a:
        print('AST error: unchanged'); open(out_p, 'w').write(src); return
    if 'R1' in rules: r1_pack(src, a, edits, log, parent_map(a))
    if 'R1x' in rules: r1x_pack(src, a, edits, log, parent_map(a))
    if 'R1c' in rules: r1x_pack(src, a, edits, log, parent_map(a), need_col=True, tag='R1c')
    if 'R1row' in rules: r1_dot(src, a, edits, log)
    if 'R2' in rules: r2_unroll(src, a, edits, log, parent_map(a))
    edits = [e if len(e) == 4 else (*e, 0) for e in edits]
    edits.sort(key=lambda e: (e[0], e[3]))
    for x, y in zip(edits, edits[1:]):
        assert x[1] <= y[0] or x[0] == x[1], 'overlapping edits'
    for b, e, t, _ in reversed(edits):
        src = src[:b] + t + src[e:]
    open(out_p, 'w').write(src)
    print('\n'.join(log) if log else 'no candidate')


if __name__ == '__main__':
    main()
