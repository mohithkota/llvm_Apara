#!/usr/bin/env python3
"""find_rules.py LIST|FILE.c [OUT.json] : FIND step of the apara-macros rewriter for ALL rules (owner 2026-12-05).
Rules (C shapes that hand code replaces with APARA instructions; INSTR_MIX_HAND_VS_OURS.md):
  R1 DOT      acc += X[..k..]*Y[..k..], 8/16-bit elements                    -> $dot
  R2 IFSEL    if (c) <one assignment> [else <one assignment>] inside a loop -> $cmov (no branch)
  R2 SHORT    inner for loop with constant trip <= 16 inside another loop   -> straight-line (no loop branch)
  R3 ELEM     a[i] = f(b[i], c[i], ...) on 8/16-bit elements, + - * & | ^    -> $v ops on whole words (+ wide ld/st)
  R3 COPY     a[i] = b[i] contiguous                                          -> wide $ld/$st (128/256)
  R5 IDX32    32-bit loop counter used as an array index in an inner loop    -> 64-bit index (no $cast per access)
'written' = the arrays are stored to inside the OUTERMOST loop that contains the candidate (not the whole function)."""
import json, os, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from find_dot import ast, strip, qual, elem_bits, base_name, stride, const, mentions, loop_var, bound_const, NARROW

ARITH = {'+', '-', '*', '&', '|', '^'}


def walk(n, f, loops=(), parents=()):
    if not isinstance(n, dict):
        return
    if n.get('kind') in ('ForStmt', 'WhileStmt', 'DoStmt'):
        loops = loops + (n,)
    f(n, loops, parents)
    for c in n.get('inner', []):
        walk(c, f, loops, parents + (n,))


def stores_in(n):
    w = set()
    def f(x, *_):
        if x.get('kind') in ('BinaryOperator', 'CompoundAssignOperator') and x.get('opcode') in \
                ('=', '+=', '-=', '*=', '/=', '&=', '|=', '^=', '<<=', '>>=', '%='):
            l = strip(x['inner'][0])
            if l.get('kind') == 'ArraySubscriptExpr': w.add(base_name(l))
        if x.get('kind') == 'UnaryOperator' and x.get('opcode') in ('++', '--'):
            l = strip(x['inner'][0])
            if l.get('kind') == 'ArraySubscriptExpr': w.add(base_name(l))
    walk(n, f)
    return w


def has_call(n):
    return n.get('kind') == 'CallExpr' or any(has_call(c) for c in n.get('inner', []) if isinstance(c, dict))


def is_assign(s):
    s = strip(s) if s else s
    if not s: return False
    if s.get('kind') == 'CompoundStmt':
        return len(s.get('inner', [])) == 1 and is_assign(s['inner'][0])
    return s.get('kind') in ('BinaryOperator', 'CompoundAssignOperator') and s.get('opcode', '').endswith('=') \
        and s.get('opcode') not in ('==', '!=', '<=', '>=') and not has_call(s)


def trip(fs):
    """constant trip count of `for (v = A; v < / <= B; v++)` or None."""
    try:
        init, cond = fs['inner'][0], fs['inner'][2]
        a = None
        for c in [init] + init.get('inner', []):
            if c.get('kind') == 'VarDecl' and c.get('inner'): a = const(c['inner'][0])
            if c.get('kind') == 'BinaryOperator' and c.get('opcode') == '=': a = const(c['inner'][1])
        b = const(cond['inner'][1]); op = cond.get('opcode')
        if a is None or b is None: return None
        return b - a + (1 if op == '<=' else 0) if op in ('<', '<=') else None
    except Exception:
        return None


def elem_ops(e, v, ok):
    """all array refs in e are stride-1 in v with narrow elements, operators in ARITH / casts / literals / scalars."""
    e = strip(e); k = e.get('kind')
    if k == 'ArraySubscriptExpr':
        ok['n'] += 1
        if stride(e['inner'][1], v) != 1: ok['bad'] = True
        if not elem_bits(e): ok['wide'] = True
        return
    if k == 'BinaryOperator':
        if e.get('opcode') not in ARITH: ok['bad'] = True
        for c in e['inner']: elem_ops(c, v, ok)
        return
    if k in ('IntegerLiteral', 'DeclRefExpr'):
        if k == 'DeclRefExpr' and e.get('referencedDecl', {}).get('name') == v: ok['bad'] = True   # value uses i itself
        return
    ok['bad'] = True


def analyse(src):
    a = ast(src)
    if not a:
        return {'file': src, 'error': 'ast'}
    out = []
    for fn in a.get('inner', []):
        if fn.get('kind') != 'FunctionDecl' or 'inner' not in fn or fn.get('loc', {}).get('includedFrom'):
            continue
        def rec(rule, n, loops, **kw):
            outer = loops[0]
            out.append({'rule': rule, 'fn': fn.get('name'), 'line': n.get('range', {}).get('begin', {}).get('line'),
                        'depth': len(loops), **kw, 'outer_stores': sorted(x for x in stores_in(outer) if x)})
        def f(n, loops, parents):
            if not loops: return
            k = n.get('kind'); op = n.get('opcode'); L = loops[-1]
            v = loop_var(L) if L.get('kind') == 'ForStmt' else None
            # R1 DOT
            mul = acc = None
            if k == 'CompoundAssignOperator' and op == '+=':
                acc, mul = strip(n['inner'][0]), strip(n['inner'][1])
            elif k == 'BinaryOperator' and op == '=':
                acc, r = strip(n['inner'][0]), strip(n['inner'][1])
                if r.get('kind') == 'BinaryOperator' and r.get('opcode') == '+':
                    x, y = strip(r['inner'][0]), strip(r['inner'][1])
                    if x.get('kind') == 'DeclRefExpr' and acc.get('kind') == 'DeclRefExpr' and \
                            x.get('referencedDecl', {}).get('id') == acc.get('referencedDecl', {}).get('id'):
                        mul = y
            if mul and acc and acc.get('kind') == 'DeclRefExpr' and mul.get('kind') == 'BinaryOperator' and \
                    mul.get('opcode') == '*' and v:
                ops = [strip(c) for c in mul['inner']]
                if all(o.get('kind') == 'ArraySubscriptExpr' for o in ops) and all(elem_bits(o) for o in ops):
                    st = [stride(o['inner'][1], v) for o in ops]
                    if not any(s in (0, None) for s in st):
                        arr = [base_name(o) for o in ops]
                        rec('R1 DOT', n, loops, arrays=arr, bits=[elem_bits(o) for o in ops], strides=st,
                            trip=trip(L), read_only=not (set(arr) & stores_in(loops[0])))
            # R2 IFSEL
            if k == 'IfStmt':
                ch = n.get('inner', [])
                then = ch[1] if len(ch) > 1 else None; els = ch[2] if len(ch) > 2 else None
                if then is not None and is_assign(then) and (els is None or is_assign(els)) and not has_call(ch[0]):
                    rec('R2 IFSEL', n, loops, has_else=els is not None)
            # R2 SHORT
            if k == 'ForStmt' and len(loops) >= 2 and loops[-1] is n:
                t = trip(n)
                if t is not None and 0 < t <= 16:
                    rec('R2 SHORT', n, loops[:-1] + (n,), trip=t)
            # R3 ELEM / COPY
            if k == 'BinaryOperator' and op == '=' and v and parents and parents[-1].get('kind') in ('CompoundStmt', 'ForStmt'):
                lhs = strip(n['inner'][0])
                if lhs.get('kind') == 'ArraySubscriptExpr' and stride(lhs['inner'][1], v) == 1:
                    rhs = strip(n['inner'][1]); ok = {'n': 0, 'bad': False, 'wide': False}
                    elem_ops(rhs, v, ok)
                    if not ok['bad'] and ok['n'] >= 1:
                        if rhs.get('kind') == 'ArraySubscriptExpr':
                            rec('R3 COPY', n, loops, narrow=bool(elem_bits(lhs)))
                        elif elem_bits(lhs) and not ok['wide']:
                            rec('R3 ELEM', n, loops, bits=elem_bits(lhs))
            # R5 IDX32
            if k == 'ArraySubscriptExpr' and v and len(loops) >= 1 and loops[-1].get('kind') == 'ForStmt':
                idx = strip(n['inner'][1])
                if idx.get('kind') == 'DeclRefExpr' and idx.get('referencedDecl', {}).get('name') == v:
                    t = qual(idx)
                    if t in ('int', 'int32_t', 'unsigned int', 'uint32_t', 'short', 'unsigned short'):
                        rec('R5 IDX32', n, loops, type=t)
        walk(fn, f)
    # one IDX32 per loop line is enough
    seen = set(); ded = []
    for c in out:
        key = (c['rule'], c['fn'], c['line']) if c['rule'] != 'R5 IDX32' else (c['rule'], c['fn'], c['depth'], c['line'])
        if key in seen: continue
        seen.add(key); ded.append(c)
    return {'file': src, 'cands': ded}


def main():
    arg = sys.argv[1]
    files = [arg] if arg.endswith('.c') else [l.split()[0] for l in open(arg) if l.strip()]
    from concurrent.futures import ThreadPoolExecutor
    with ThreadPoolExecutor(2) as ex:
        res = list(ex.map(analyse, files))
    if len(sys.argv) > 2:
        json.dump(res, open(sys.argv[2], 'w'), indent=1)
    rules = ['R1 DOT', 'R2 IFSEL', 'R2 SHORT', 'R3 ELEM', 'R3 COPY', 'R5 IDX32']
    P = collections.Counter(); C = collections.Counter(); progs = collections.defaultdict(list)
    ok = [r for r in res if 'error' not in r]
    for r in ok:
        rs = {c['rule'] for c in r['cands']}
        for x in rs: P[x] += 1; progs[x].append(os.path.basename(r['file']).split('_')[0])
        for c in r['cands']: C[c['rule']] += 1
        if any(c['rule'] == 'R1 DOT' and c.get('read_only') for c in r['cands']): P['R1 DOT read-only'] += 1
    print(f'programs analysed {len(ok)} (ast errors {len(res) - len(ok)})')
    for k in rules + ['R1 DOT read-only']:
        print(f'{k:20} programs {P[k]:4} ({100 * P[k] / max(len(ok), 1):4.0f}%)  places {C[k]:5}   ' +
              (' '.join(progs[k][:24]) if len(ok) <= 40 else ''))


if __name__ == '__main__':
    main()
