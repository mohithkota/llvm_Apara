#!/usr/bin/env python3
"""isa_spec.py : THE table of APARA-C macros = every (instruction, type) pair the APARA hardware executes correctly.
Source: ~/engine_isp/docs/APARA_ISA_VERIFIED.md section 10 (1,516 measured cases): only 'Y' cells; 'W' (wrong value),
'X' (crash), '-' (refused), '~' (no meaning) are excluded and listed in EXCLUDED with the reason.
Each row: (macro name, asm template, operand kinds, result kind, group). The generator (gen_*.py) turns rows into
apara.h macros (C meaning = reference for gcc), back-end instruction defs + name->instruction mapping, and tests.
Operand kinds: r = 64-bit register value (long long), i = immediate, m = memory address, p2/p4 = register pair / quad."""
import itertools, json, sys

SI = ['i8', 'i16', 'i32', 'i64']                 # signed scalars a C program can hold (i4 handled below)
SU = ['u8', 'u16', 'u32', 'u64']
S4 = ['i4', 'u4']
SF = ['f4', 'f8', 'f16', 'f32', 'f64']
VI = ['vi4', 'vi8', 'vi16', 'vi32']
VU = ['vu4', 'vu8', 'vu16', 'vu32']
VF = ['vf4', 'vf8', 'vf16', 'vf32']
ROWS = []; EXCLUDED = []
def row(name, asm, ops, res, group, ty, note=''):
    ROWS.append(dict(name=name, asm=asm, ops=ops, res=res, group=group, type=ty, note=note))
def excl(what, why): EXCLUDED.append(dict(what=what, why=why))

# ---- scalar ALU (10.1): + - * on every scalar int + float; / on ints + f32/f64; bitwise + shifts on ints
ALU = {'add': '+', 'sub': '-', 'mul': '*', 'div': '/', 'or': '|', 'and': '&', 'xor': '^', 'nor': '~|', 'nand': '~&',
       'xnor': '~^', 'shl': '<<', 'shr': '>>'}
for op, sym in ALU.items():
    for t in SI + SU + S4:
        row(f'__apara_{op}_{t}', f'{sym} $rd (${t}) $rs1 $rs2', 'rr', 'r', 'alu', t)
    for t in SF:
        if op in ('add', 'sub', 'mul') or (op == 'div' and t in ('f32', 'f64')):
            row(f'__apara_{op}_{t}', f'{sym} $rd (${t}) $rs1 $rs2', 'rr', 'r', 'alu-float', t)
excl('/ on f4 f8 f16', 'simulator crashes (X)'); excl('bitwise / shifts on floats', 'X')
excl('scalar $max / $min', 'not executable (X), use compare + $cmov')
for t in SI + SU + S4:
    row(f'__apara_addi_{t}', f'+ $rd (${t}) $rs1 $imm', 'ri', 'r', 'alu-imm', t, 'imm in [-512, 511]')
for t in ('f32', 'f64'):
    row(f'__apara_fsqrt_{t}', f'$fsqrt $rd (${t}) $rs1', 'r', 'r', 'alu-float', t)
# ---- $v + - * (+ $replicate) (10.1): vi8..vi32, vu8..vu32, vf4..vf32 (vi4 / vu4 give wrong values: W)
for op, sym in (('add', '+'), ('sub', '-'), ('mul', '*')):
    for t in VI[1:] + VU[1:] + VF:
        row(f'__apara_v{op}_{t}', f'$v {sym} $rd (${t}) $rs1 $rs2', 'rr', 'r', 'valu', t)
        row(f'__apara_v{op}_rep_{t}', f'$v {sym} $rd (${t}) $rs1 $rs2 $replicate', 'rr', 'r', 'valu', t)
excl('$v on vi4 / vu4', 'wrong values (W)')
# ---- $vreduce (10.1): + on all vector types; * on 32-bit lanes; $max / $min on all vector types
for t in VI + VU + VF:
    row(f'__apara_vreduce_add_{t}', f'$vreduce + $rd (${t}) $rs1', 'r', 'r', 'vreduce', t)
    row(f'__apara_vreduce_max_{t}', f'$vreduce $max $rd (${t}) $rs1', 'r', 'r', 'vreduce', t)
    row(f'__apara_vreduce_min_{t}', f'$vreduce $min $rd (${t}) $rs1', 'r', 'r', 'vreduce', t)
for t in ('vi32', 'vu32', 'vf32'):
    row(f'__apara_vreduce_mul_{t}', f'$vreduce * $rd (${t}) $rs1', 'r', 'r', 'vreduce', t)
excl('$vreduce & | ^ ~^', 'refused by the assembler')
# ---- $dot [$accumulate] (10.1): every vector type; $accumulate correct for int vectors only (float: W)
for t in VI + VU + VF:
    row(f'__apara_dot_{t}', f'$dot $rd (${t}) $rs1 $rs2', 'rr', 'r', 'dot', t)
for t in VI + VU:
    row(f'__apara_dot_acc_{t}', f'$dot $accumulate $rd (${t}) $rs1 $rs2', 'arr', 'r', 'dot', t, 'rd tied to acc')
excl('$dot $accumulate on vf*', 'accumulator ignored (W): add separately')
# ---- $abs (10.1): every vector type, u4..u32, all floats (signed scalar $abs is W; u64 W)
for t in VI + VU + VF + ['u4', 'u8', 'u16', 'u32'] + SF:
    row(f'__apara_abs_{t}', f'$abs $rd (${t}) $rs1', 'r', 'r', 'abs', t)
excl('$abs on i4..i64, u64', 'wrong values (W): per-lane split of a scalar')
# ---- $cast scalar (10.3): narrowing / widening keeps the SOURCE extension; correct uses: source tag = value's type
for s in SI + SU + S4 + SF:
    for d in SI + SU + SF:
        row(f'__apara_cast_{d}_from_{s}', f'$cast (${d}) $rd (${s}) $rs1', 'r', 'r', 'cast', f'{s}->{d}',
            'int->int: source extension only (destination width ignored, ISA 10.3)')
# ---- $cast vector (10.4): same width or one width step; widening -> register pair, narrowing <- pair
W = {'4': 0, '8': 1, '16': 2, '32': 3}
for fam_s in (VI, VU, VF):
    for s in fam_s:
        for fam_d in (VI, VU, VF):
            for d in fam_d:
                ws, wd = W[s.lstrip('viuf')], W[d.lstrip('viuf')]
                if abs(ws - wd) > 1: continue
                if (s.startswith('vi') or s.startswith('vu')) and d.startswith('vf') and not (wd >= ws + 1 or (ws, wd) in ((2, 2), (3, 3))):
                    continue    # '~' cells (int lane value without an exact float): not judged
                res = 'p2' if wd > ws else 'r'; ops = 'p2' if wd < ws else 'r'
                row(f'__apara_vcast_{d}_from_{s}', f'$cast (${d}) $rd (${s}) $rs1', ops, res, 'vcast', f'{s}->{d}')
# ---- memory (10.2): $ld / $st of 8..64-bit ints, floats, u128 (pair), u256 (quad); [r+imm] and [r+r ++n]
for t in SI + SU + ['f8', 'f16', 'f32', 'f64']:
    row(f'__apara_ld_{t}', f'$ld (${t}) $rd [$rs1 + $imm]', 'm', 'r', 'mem', t)
    row(f'__apara_st_{t}', f'$st (${t}) [$rs1 + $imm] $rs2', 'mr', '-', 'mem', t)
    row(f'__apara_ldpi_{t}', f'$ld (${t}) $rd [$rs1 + $rs2 ++$n]', 'mpi', 'r', 'mem-postinc', t, 'n in [-16, 15]')
row('__apara_ld_u128', '$ld ($u128) $rd [$rs1 + $imm]', 'm', 'p2', 'mem', 'u128')
row('__apara_st_u128', '$st ($u128) [$rs1 + $imm] $rs2', 'mp2', '-', 'mem', 'u128')
row('__apara_ld_u256', '$ld ($u256) $rd [$rs1 + $imm]', 'm', 'p4', 'mem', 'u256')
row('__apara_st_u256', '$st ($u256) [$rs1 + $imm] $rs2', 'mp4', '-', 'mem', 'u256')
row('__apara_ld_be64', '$ld ($u64) $rd [$rs1 + $imm]', 'm', 'r', 'mem', 'u64',
    'big-endian 64-bit word from a byte array (aligned): the legal form of the pointer-cast word load')
row('__apara_ld_be32', '$ld ($u32) $rd [$rs1 + $imm]', 'm', 'r', 'mem', 'u32', 'big-endian 32-bit word from bytes')
# ---- untyped (10.5): $set, $slice, $pack; $cmov (10.2) on scalar test types (rd move form)
row('__apara_set', '$set $rd $idx $imm', 'ii', 'r', 'bits', '-', 'one 16-bit field')
row('__apara_slice', '$slice $rd $hi $lo $rs1', 'rii', 'r', 'bits', '-')
for tot, wd in ((64, 32), (64, 16), (64, 8), (128, 64), (256, 64), (128, 32)):
    row(f'__apara_pack_{tot}_{wd}', f'$pack {tot} $rd {wd} $rs1', f'p{tot // wd}', 'r' if tot == 64 else f'p{tot // 64}',
        'bits', '-', f'{tot // wd} source registers, first = most significant')
for c, sym in (('eq', '=='), ('gt', '>'), ('lt', '<'), ('ge', '>='), ('le', '<='), ('ne', '!=')):
    for t in SI + SU[:-1] + S4 + SF:
        row(f'__apara_cmov_{c}_{t}', f'$cmov ? (${t}) $rt {sym} $rd $rs1', 'trf', 'r', 'cmov', t,
            'rd = (rt cond 0) ? rs1 : old rd')
excl('$cmov on u64 tests, vector / u128 / u256 tests', 'W / ~')
excl('control: ? $goto, $call, $return, $halt, $null', 'not data operations: C control flow stays C (if / for / calls)')

if __name__ == '__main__':
    by = {}
    for r in ROWS: by[r['group']] = by.get(r['group'], 0) + 1
    print(f'{len(ROWS)} macros (instruction x type pairs that run correctly)')
    for g, n in sorted(by.items(), key=lambda x: -x[1]): print(f'  {g:12} {n}')
    print(f'{len(EXCLUDED)} excluded forms (with reasons)')
    if len(sys.argv) > 1: json.dump(dict(rows=ROWS, excluded=EXCLUDED), open(sys.argv[1], 'w'), indent=1)
