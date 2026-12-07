#!/usr/bin/env python3
"""find_dot.py LIST|FILE.c [OUT.json] : FIND step of the apara-macros rewriter, rule DOT (owner 2026-12-05).
A dot candidate = a for loop whose body (only statement, or one of its statements) is
    acc += X[..k..] * Y[..k..]        or   acc = acc + X[..] * Y[..]   (casts allowed around the operands)
with X, Y arrays (global / local / parameter) of 8- or 16-bit integer elements and acc an integer scalar.
Reported per candidate: element types, acc type, loop bound constant?, index stride of k in each operand (1 = row,
>1 = column), arrays written anywhere in the same function?, nesting depth. Uses clang's own AST (json)."""
import json, os, re, subprocess, sys, collections
B = os.path.expanduser('~/llvm_src/build/bin/clang')
NARROW = {'signed char': 8, 'char': 8, 'unsigned char': 8, 'int8_t': 8, 'uint8_t': 8,
          'short': 16, 'unsigned short': 16, 'int16_t': 16, 'uint16_t': 16}


def ast(src):
    r = subprocess.run([B, '--target=apara', '-fsyntax-only', '-w', '-Xclang', '-ast-dump=json', src],
                       capture_output=True, text=True, timeout=120)
    return json.loads(r.stdout) if r.returncode == 0 and r.stdout else None


def strip(n):
    while n and n.get('kind') in ('ImplicitCastExpr', 'CStyleCastExpr', 'ParenExpr'):
        n = n['inner'][0]
    return n


def qual(n):
    t = n.get('type', {})
    return t.get('desugaredQualType', t.get('qualType', ''))


def elem_bits(sub):
    t = qual(sub).replace('const ', '').replace('volatile ', '').strip()
    return NARROW.get(t) or NARROW.get(sub.get('type', {}).get('qualType', '').replace('const ', '').strip())


def base_name(sub):
    n = strip(sub['inner'][0])
    while n and n.get('kind') == 'ArraySubscriptExpr':
        n = strip(n['inner'][0])
    return n.get('referencedDecl', {}).get('name') if n and n.get('kind') == 'DeclRefExpr' else None


def stride(idx, var):
    """coefficient of var in an index expression (None = not affine / unknown)."""
    n = strip(idx)
    k = n.get('kind')
    if k == 'DeclRefExpr':
        return 1 if n.get('referencedDecl', {}).get('name') == var else 0
    if k == 'IntegerLiteral':
        return 0
    if k == 'BinaryOperator':
        a, b = n['inner']; op = n['opcode']
        sa, sb = stride(a, var), stride(b, var)
        if sa is None or sb is None:
            return None
        if op in ('+', '-'):
            return sa + sb if op == '+' else sa - sb
        if op == '*':
            ca, cb = const(a), const(b)
            if sa == 0 and sb == 0: return 0
            if sa and cb is not None: return sa * cb
            if sb and ca is not None: return sb * ca
            if sa == 0 and sb == 0: return 0
            return 'sym' if (sa or sb) else 0
        return None if (sa or sb) else 0
    if k == 'ArraySubscriptExpr':
        return None if mentions(n, var) else 0
    return None if mentions(n, var) else 0


def const(n):
    n = strip(n)
    return int(n['value']) if n.get('kind') == 'IntegerLiteral' else None


def mentions(n, var):
    if n.get('kind') == 'DeclRefExpr' and n.get('referencedDecl', {}).get('name') == var:
        return True
    return any(mentions(c, var) for c in n.get('inner', []) if isinstance(c, dict))


def walk(n, f, depth=0, loops=()):
    if not isinstance(n, dict):
        return
    if n.get('kind') == 'ForStmt':
        loops = loops + (n,)
    f(n, loops)
    for c in n.get('inner', []):
        walk(c, f, depth + 1, loops)


def loop_var(fs):
    init = fs['inner'][0] if fs.get('inner') else None
    if not init: return None
    for c in [init] + init.get('inner', []):
        if c.get('kind') == 'VarDecl': return c.get('name')
        if c.get('kind') == 'BinaryOperator' and c.get('opcode') == '=':
            l = strip(c['inner'][0]); return l.get('referencedDecl', {}).get('name')
    return None


def bound_const(fs):
    cond = fs['inner'][2] if len(fs.get('inner', [])) > 2 else None
    if not cond or cond.get('kind') != 'BinaryOperator': return False
    return const(cond['inner'][1]) is not None


def written(fn, names):
    w = set()
    def f(n, _):
        if n.get('kind') in ('BinaryOperator', 'CompoundAssignOperator') and n.get('opcode', '').endswith('=') \
                and n.get('opcode') not in ('==', '!=', '<=', '>='):
            l = strip(n['inner'][0])
            if l.get('kind') == 'ArraySubscriptExpr':
                b = base_name(l)
                if b in names: w.add(b)
    walk(fn, f)
    return w


def analyse(src):
    a = ast(src)
    if not a:
        return {'file': src, 'error': 'ast'}
    out = []
    mainfile = os.path.abspath(src)
    for fn in a.get('inner', []):
        if fn.get('kind') != 'FunctionDecl' or 'inner' not in fn:
            continue
        loc = fn.get('loc', {})
        if loc.get('includedFrom'):
            continue
        cands = []
        def f(n, loops):
            if not loops: return
            k = n.get('kind'); op = n.get('opcode')
            mul = None; acc = None
            if k == 'CompoundAssignOperator' and op == '+=':
                acc, mul = strip(n['inner'][0]), strip(n['inner'][1])
            elif k == 'BinaryOperator' and op == '=':
                acc, r = strip(n['inner'][0]), strip(n['inner'][1])
                if r.get('kind') == 'BinaryOperator' and r.get('opcode') == '+':
                    x, y = strip(r['inner'][0]), strip(r['inner'][1])
                    if x.get('kind') == 'DeclRefExpr' and acc.get('kind') == 'DeclRefExpr' and \
                            x.get('referencedDecl', {}).get('id') == acc.get('referencedDecl', {}).get('id'):
                        mul = y
            if not mul or mul.get('kind') != 'BinaryOperator' or mul.get('opcode') != '*': return
            if acc.get('kind') != 'DeclRefExpr': return
            ops = [strip(c) for c in mul['inner']]
            if not all(o.get('kind') == 'ArraySubscriptExpr' for o in ops): return
            bits = [elem_bits(o) for o in ops]
            if not all(bits): return
            L = loops[-1]; v = loop_var(L)
            if not v: return
            st = [stride(o['inner'][1], v) for o in ops]
            if any(s in (0, None) for s in st): return
            cands.append({'line': n.get('range', {}).get('begin', {}).get('line') or n.get('loc', {}).get('line'),
                          'arrays': [base_name(o) for o in ops], 'bits': bits, 'acc_type': qual(acc),
                          'strides': st, 'const_bound': bound_const(L), 'depth': len(loops)})
        walk(fn, f)
        if cands:
            w = written(fn, {x for c in cands for x in c['arrays']})
            for c in cands:
                c['fn'] = fn.get('name'); c['arrays_written'] = sorted(set(c['arrays']) & w)
                out.append(c)
    return {'file': src, 'cands': out}


def main():
    arg = sys.argv[1]
    files = [arg] if arg.endswith('.c') else [l.split()[0] for l in open(arg) if l.strip()]
    from concurrent.futures import ThreadPoolExecutor
    with ThreadPoolExecutor(2) as ex:
        res = list(ex.map(analyse, files))
    if len(sys.argv) > 2:
        json.dump(res, open(sys.argv[2], 'w'), indent=1)
    P = collections.Counter()
    for r in res:
        if 'error' in r: P['ast error'] += 1; continue
        P['programs'] += 1
        c = r['cands']
        if c: P['programs with a dot candidate'] += 1
        if any(all(s == 1 for s in x['strides']) for x in c): P['  ... both operands contiguous (row x row)'] += 1
        if any(any(s not in (1,) for s in x['strides']) for x in c): P['  ... an operand strided / symbolic (column)'] += 1
        if any(not x['arrays_written'] for x in c): P['  ... arrays read-only in the function'] += 1
        if any(x['const_bound'] for x in c): P['  ... constant trip count'] += 1
    for k, v in P.items(): print(f'{k:50} {v}')
    for r in res:
        for x in r.get('cands', []):
            print(f"{os.path.basename(r['file'])}:{x['line']} {x['fn']} {x['arrays']} bits={x['bits']} acc={x['acc_type']} "
                  f"stride={x['strides']} const={x['const_bound']} depth={x['depth']} written={x['arrays_written']}")


if __name__ == '__main__':
    main()
