#!/usr/bin/env python3
"""check_emit.py OUT.mcode : EMITS check for emit_all.c -- each f_<name> must contain exactly its APARA instruction with
its type tag (test tool only; the macro layer itself is TableGen + clang). Prints per-group counts and every failure."""
import re, sys, collections
txt = open(sys.argv[1]).read()
blocks = {}; cur = None
for line in txt.split('\n'):
    m = re.match(r'^(f_\w+?)(_bb\d+)?:', line)
    if m and not m.group(2): cur = m.group(1); blocks[cur] = []
    elif re.match(r'^\w+:', line) and not re.match(r'^f_\w+_bb\d+:', line): cur = None
    elif cur: blocks[cur].append(line.strip())
R = r'\$r\d+'
ALU = dict(add='+', sub='-', mul='*', div='/', or_='|', and_='&', xor='^', nor='~|', nand='~&', xnor='~^', shl='<<', shr='>>')
CC = dict(eq='==', gt='>', lt='<', ge='>=', le='<=', ne='!=')
def expect(n):
    e = re.escape
    m = re.match(r'(add|sub|mul|div|or|and|xor|nor|nand|xnor|shl|shr)_(\w+)$', n)
    if m: return 'alu', rf'^{e(ALU.get(m[1], ALU.get(m[1] + "_", "")))} {R} \(\${m[2]}\) {R} {R}$'
    m = re.match(r'addi_(\w+)$', n)
    if m: return 'alu', rf'^\+ {R} \(\${m[1]}\) {R} -7$'
    m = re.match(r'fsqrt_(\w+)$', n)
    if m: return 'alu', rf'^\$fsqrt {R} \(\${m[1]}\) {R}$'
    m = re.match(r'v(add|sub|mul)(_rep)?_(\w+)$', n)
    if m: return 'valu', rf'^\$v {e(ALU[m[1]])} {R} \(\${m[3]}\) {R} {R}' + (r' \$replicate$' if m[2] else '$')
    m = re.match(r'vreduce_(add|max|min|mul)_(\w+)$', n)
    if m: return 'vreduce', rf'^\$vreduce {e(dict(add="+", max="$max", min="$min", mul="*")[m[1]])} {R} \(\${m[2]}\) {R}$'
    m = re.match(r'dot(_acc)?_(\w+)$', n)
    if m: return 'dot', rf'^\$dot {"\\$accumulate " if m[1] else ""}{R} \(\${m[2]}\) {R} {R}$'
    m = re.match(r'abs_(\w+)$', n)
    if m: return 'abs', rf'^\$abs {R} \(\${m[1]}\) {R}$'
    m = re.match(r'(v?)cast_(\w+)_from_(\w+)$', n)
    if m: return 'vcast' if m[1] else 'cast', rf'^\$cast \(\${m[2]}\) {R} \(\${m[3]}\) {R}$'
    m = re.match(r'(ld|st|ldpi)_(\w+)$', n)
    if m:
        t = {'be64': 'u64', 'be32': 'u32'}.get(m[2], m[2])
        if m[1] == 'ld': return 'mem', rf'^\$ld \(\${t}\) {R} \[{R} \+ -?\d+\]$'
        if m[1] == 'st': return 'mem', rf'^\$st \(\${t}\) \[{R} \+ -?\d+\] {R}$'
        return 'mem', rf'^\$ld \(\${t}\) {R} \[{R} \+ {R} \+\+2\]$'
    if n == 'set': return 'bits', rf'^\$set {R} 3 4660$'
    if n == 'slice': return 'bits', rf'^\$slice {R} 47 8 {R}$'
    # 2026-12-06 (owner: "we move as the engine behaves"): the assembler refuses $pack with more than 2 input registers,
    # so pack_64_16 and pack_128_32 are legal sequences ending in $pack 64 .. 32 (2 inputs)
    if n in ('pack_64_16', 'pack_128_32', 'pack_64_8'): return 'bits', rf'^\$pack 64 {R} 32 {R}$'
    m = re.match(r'pack_(\d+)_(\d+)$', n)
    if m: return 'bits', rf'^\$pack {m[1]} {R} {m[2]} {R}$'
    m = re.match(r'cmov_(\w+?)_(\w+)$', n)
    if m: return 'cmov', rf'^\$cmov \? \(\${m[2]}\) {R} {e(CC[m[1]])} {R} {R}$'
    return None, None
ok = collections.Counter(); tot = collections.Counter(); bad = []
for f, lines in sorted(blocks.items()):
    n = f[2:]; g, rx = expect(n)
    if not g: continue
    tot[g] += 1
    hit = [l for l in lines if re.search(rx, l)]
    if hit: ok[g] += 1
    else: bad.append((n, [l for l in lines if l and not l.startswith(('||', ';', '$null', '//'))][:6]))
for g in sorted(tot): print(f'{g:8} {ok[g]:4} / {tot[g]}')
print(f'TOTAL    {sum(ok.values()):4} / {sum(tot.values())}')
for n, ls in bad[:60]: print('MISS', n, '|', ' ; '.join(ls))
