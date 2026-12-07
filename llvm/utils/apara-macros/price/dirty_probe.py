#!/usr/bin/env python3
"""dirty_probe.py OUTDIR : what the SIMULATOR does with "dirty" operands (upper bits not sign / zero-extended from the
type width) for every integer ALU instruction x type of isa/isa_spec.json -- hand-made mcode, no compiler.
Owner 2026-12-06: "we move as the engine behaves" -> the gcc reference (compiler/include/apara_c.h) must model the
simulator. Per instruction x type: rd = op(rs1, rs2) for operand pairs (D1, C), (C, D1), (D1, D2), (D2, D1), (C, C2);
every result stored to memory; the simulator's post-condition check (expected 0) reports the actual value.
Then every candidate rule  rs1 in {raw, sx, zx} x rs2 in {raw, sx, zx} x result in {raw, sx, zx} (op in 64 bits)
is tested against all pairs; the matching rules are printed (rules.tsv)."""
import json, os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.expanduser('~/llvm_frontend_complier/engine/AjitHpcAccelRepo/AjitHpcAccel/engine_isp/assembler/bin')
M64 = (1 << 64) - 1
D1, D2, C, C2 = 0x8000000000000081, 0x0123456789abcdef, 0x3, 0x5
PAIRS = [(D1, C), (C, D1), (D1, D2), (D2, D1), (C, C2)]
SHIFT_PAIRS = [(D1, 3), (D2, 5), (C, 2)]           # rs2 = shift count (clean, small)
DIV_PAIRS = [(D1, 3), (D2, 7), (C, 2), (D1, D2)]

def sets(r, v):
    """$set writes ONE 16-bit field into an otherwise-zero register (v0 of this probe assumed an insert: read-back
    showed only the low field). Like the compiler: four fields in r10..r13, OR-ed into r."""
    parts = [f'$set $r{10 + k} {i} {(v >> (8 * i)) & 0xffff}' for k, i in enumerate((6, 4, 2, 0))]
    return parts + [f'| $r{r} ($u64) $r10 $r11', f'| $r{r} ($u64) $r{r} $r12', f'| $r{r} ($u64) $r{r} $r13']

def program(cases):
    """cases: list of (asm with rd/rs1/rs2 filled, value1, value2); result of case k stored at word 0x100 + k"""
    lines = ['start:', '||', '    $set $r27 0 32760', '    $set $r28 0 1024', ';']
    for k, (asm, a, b) in enumerate(cases):
        for s in sets(1, a) + sets(2, b):
            lines += ['||', '    ' + s, ';']
        lines += ['||', '    ' + asm, ';', '||', f'    $st ($u64) [$r28 + {8 * k}] $r3', ';']
    lines += ['||', '    $halt', ';', '']
    return '\n'.join(lines)

def run(path, cases):
    open(path + '.mcode', 'w').write(program(cases))
    open(path + '.dm', 'w').write('0x80: 0x0\n')
    open(path + '.res', 'w').write(''.join(f'0 mem {hex(128 + k)} 0x0 0xffffffffffffffff\n' for k in range(len(cases))))
    subprocess.run(f'{TOOLS}/mcode_align {path}.mcode > {path}.aligned 2> {path}.align.err && '
                   f'{TOOLS}/mcode_assemble {path}.aligned > {path}.obj 2> {path}.as.err && '
                   f'timeout 60 {TOOLS}/mcode_run -p 0x0 -i {path}.obj -d {path}.dm -r {path}.res > {path}.log 2>&1',
                   shell=True)
    out = [0] * len(cases)
    for l in open(path + '.log', errors='replace'):
        m = re.search(r'PostCondition Mem\[0x([0-9a-f]+)\] = (0x[0-9a-f]+)', l)
        if m: out[int(m.group(1), 16) - 128] = int(m.group(2), 16)
    err = open(path + '.align.err').read() + open(path + '.as.err').read()
    return out, (re.search(r'Error:[^\n]*', err).group(0) if 'Error' in err else '')

def sx(v, w): v &= (1 << w) - 1; return (v - (1 << w)) & M64 if w < 64 and v >> (w - 1) else v
def zx(v, w): return v & ((1 << w) - 1)
def sxo(v, w):
    """the simulator's observed 'sign extension' (2026-12-06): ones OR-ed in above the width when the sign bit is 1,
    upper bits left as they are when it is 0 (a correct sign extension would also clear them)"""
    return (v | (M64 ^ ((1 << w) - 1))) & M64 if w < 64 and (v >> (w - 1)) & 1 else v & M64
TR = {'raw': lambda v, w: v & M64, 'sx': sx, 'zx': zx, 'sxo': sxo}
def s64(v): return v - (1 << 64) if v >> 63 else v
OPS = {'+': lambda a, b: a + b, '-': lambda a, b: a - b, '*': lambda a, b: a * b, '|': lambda a, b: a | b,
       '&': lambda a, b: a & b, '^': lambda a, b: a ^ b, '~|': lambda a, b: ~(a | b), '~&': lambda a, b: ~(a & b),
       '~^': lambda a, b: ~(a ^ b)}

def main():
    out = sys.argv[1]; os.makedirs(out, exist_ok=True)
    rows = json.load(open(os.path.join(HERE, '..', 'isa', 'isa_spec.json')))['rows']
    rows = [r for r in rows if r['group'] == 'alu' and r['ops'] == 'rr' and not re.search(r'\(\$f', r['asm'])]
    # sanity: the registers hold the intended values ($or with 0 -> rd)
    chk, e = run(os.path.join(out, 'sanity'), [('| $r3 ($u64) $r1 $r2', D1, 0), ('| $r3 ($u64) $r1 $r2', D2, 0)])
    print('sanity read-back', [hex(x) for x in chk], 'expected', hex(D1), hex(D2), e)
    tsv = open(os.path.join(out, 'rules.tsv'), 'w'); tsv.write('instruction\ttype\tmatching rules (rs1, rs2, result)\tobserved\n')
    for r in rows:
        m = re.match(r'(\S+) \$rd \(\$(\w)(\d+)\) \$rs1 \$rs2', r['asm'])
        if not m: continue
        op, sgn, w = m.group(1), m.group(2), int(m.group(3))
        pairs = SHIFT_PAIRS if op in ('<<', '>>') else DIV_PAIRS if op == '/' else PAIRS
        asm = r['asm'].replace('$rd', '$r3').replace('$rs1', '$r1').replace('$rs2', '$r2')
        got, e = run(os.path.join(out, r['name'].replace('__apara_', '')), [(asm, a, b) for a, b in pairs])
        match = []
        for t1 in TR:
            for t2 in TR:
                for tr in TR:
                    ok = True
                    for (a, b), g in zip(pairs, got):
                        x, y = TR[t1](a, w), TR[t2](b, w)
                        if op in OPS: v = OPS[op](x, y)
                        elif op == '<<': v = x << (y & 63)
                        elif op == '>>': v = (s64(x) >> (y & 63)) if sgn == 'i' else (x >> (y & 63))
                        elif op == '/':
                            if y == 0: ok = False; break
                            if sgn == 'i':      # exact truncating division (v1 used float division: 64-bit precision loss)
                                qa, qb = s64(x), s64(y); q = abs(qa) // abs(qb); v = -q if (qa < 0) != (qb < 0) else q
                            else:
                                v = x // y
                        else: ok = False; break
                        if (TR[tr](v & M64, w) & M64) != g: ok = False; break
                    if ok: match.append(f'{t1},{t2},{tr}')
        tsv.write(f"{op}\t{sgn}{w}\t{' | '.join(match) or 'NONE'}\t{' '.join(hex(g) for g in got)}{('  ' + e) if e else ''}\n")
    tsv.close(); print(open(os.path.join(out, 'rules.tsv')).read())

if __name__ == '__main__':
    main()
