#!/usr/bin/env python3
"""bench_timing.py OUTDIR [--filter REGEX] : P1a timing facts of every INTEGER APARA instruction x type, measured on
the simulator (no compiler involved).
Source of the instruction list: ../isa/isa_spec.json (= APARA_ISA_VERIFIED.md section 10, 'Y' cells only).
Floats are out of scope (owner 2026-12-05): rows with an f / vf type, $fsqrt and int<->float casts are skipped.
For every row three hand-made mcode programs run on the simulator (mcode_align -> mcode_assemble -> mcode_run):
  BASE  : start + register setup + halt
  CHAIN : BASE + N=32 bundles, each ONE instruction whose input is the previous one's result
          -> latency (bundles until a result can be used) = (ticks(CHAIN) - ticks(BASE)) / N
  WIDTH : BASE + M=16 bundles, each K independent copies (K = 8, memory ops K = 4; plus K = 5 for memory)
          -> ticks per bundle = (ticks(WIDTH) - ticks(BASE)) / M  (1.00 = K copies fit in one bundle, no stall);
             an assembler / aligner refusal is recorded as the limit.
Output: OUTDIR/timing.tsv (one row per instruction x type) and OUTDIR/progs/ (every program + its log)."""
import json, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.expanduser('~/llvm_frontend_complier/engine/AjitHpcAccelRepo/AjitHpcAccel/engine_isp/assembler/bin')
N, M = 32, 16

def is_float(r):
    a = r['asm']
    return bool(re.search(r'\(\$v?f\d+\)', a)) or '$fsqrt' in a

def fill(asm, **k):
    out = asm
    for key in ('rd', 'rs1', 'rs2', 'rt', 'imm', 'idx', 'hi', 'lo', 'n'):
        if key in k: out = re.sub(r'\$' + key + r'\b', k[key], out)
    return out

def reg(i): return f'$r{i}'

def chain_inst(r):
    """one instruction whose input is $r1 and whose result is $r1 (or None if the form has no input)."""
    ops, a = r['ops'], r['asm']
    if ops in ('rr', 'arr'): return fill(a, rd=reg(1), rs1=reg(1), rs2=reg(2))
    if ops == 'ri': return fill(a, rd=reg(1), rs1=reg(1), imm='3')
    if ops in ('r', 'p2', 'p4', 'p8'): return fill(a, rd=reg(1), rs1=reg(1))
    if ops == 'rii': return fill(a, rd=reg(1), rs1=reg(1), hi='15', lo='8')
    if ops == 'trf': return fill(a, rd=reg(1), rs1=reg(2), rt=reg(1))
    if ops == 'm': return fill(a, rd=reg(1), rs1=reg(1), imm='0')           # pointer chase on zero memory (address 0)
    if ops == 'mpi': return fill(a, rd=reg(1), rs1=reg(28), rs2=reg(3), n='1')   # chain through the post-incremented index
    return None                                                              # st, set: no result to chain

def width_inst(r, i):
    """copy i of K independent instructions (dests apart so pairs / quads never overlap)."""
    ops, a, res = r['ops'], r['asm'], r['res']
    step = {'p2': 2, 'p4': 4}.get(res, 1)
    d = reg(10 + i * step) if 10 + i * step + step - 1 <= 25 else None
    if d is None: return None
    if ops in ('rr', 'arr'): return fill(a, rd=d, rs1=reg(2), rs2=reg(3))
    if ops == 'ri': return fill(a, rd=d, rs1=reg(2), imm='3')
    if ops in ('r', 'p2', 'p4', 'p8'): return fill(a, rd=d, rs1=reg(2))
    if ops == 'rii': return fill(a, rd=d, rs1=reg(2), hi='15', lo='8')
    if ops == 'trf': return fill(a, rd=d, rs1=reg(2), rt=reg(3))
    if ops == 'm': return fill(a, rd=d, rs1=reg(28), imm=str(32 * i))
    if ops == 'mpi': return fill(a, rd=d, rs1=reg(28), rs2=reg(4 + i), n='1')
    if ops in ('mr', 'mp2', 'mp4'): return fill(a, rs1=reg(28), imm=str(64 + 32 * i), rs2=reg(2))
    if ops == 'ii': return fill(a, rd=d, idx='0', imm=str(100 + i))
    return None

def program(body_bundles):
    setup = ['$set $r27 0 32760', '$set $r28 0 1024'] + [f'$set $r{i} 0 {i + 2}' for i in range(1, 7)]
    setup2 = [f'$set $r{i} 0 {i + 2}' for i in range(7, 10)]
    lines = ['start:', '||'] + ['    ' + s for s in setup] + [';', '||'] + ['    ' + s for s in setup2] + [';']
    for b in body_bundles: lines += ['||'] + ['    ' + s for s in b] + [';']
    lines += ['||', '    $halt', ';', '']
    return '\n'.join(lines)

def run(path, text):
    open(path + '.mcode', 'w').write(text)
    open(path + '.dm', 'w').write('0x80: 0x0\n'); open(path + '.res', 'w').write('')
    p = subprocess.run(f'{TOOLS}/mcode_align {path}.mcode > {path}.aligned 2> {path}.align.err && '
                       f'{TOOLS}/mcode_assemble {path}.aligned > {path}.obj 2> {path}.as.err && '
                       f'timeout 60 {TOOLS}/mcode_run -p 0x0 -i {path}.obj -d {path}.dm -r {path}.res > {path}.log 2>&1',
                       shell=True)
    # the aligner REPORTS bundle-rule violations ("Error: Too many load/store ... (limit is 4)", divide limit 1) but
    # still exits 0 and the simulator runs the illegal bundle: any "Error:" line is a refusal
    errs = ''.join(open(path + e, errors='replace').read() for e in ('.align.err', '.as.err') if os.path.exists(path + e))
    em = re.search(r'Error:[^\n]*', errs)
    if em: return None, em.group(0)[:120]
    if p.returncode != 0:
        err = ''
        for e in ('.align.err', '.as.err', '.log'):
            if os.path.exists(path + e): err += open(path + e, errors='replace').read()
        return None, (re.findall(r'(?im)^.*(error|illegal|exceed|too many|abort).*$', err) or [err.strip()[-120:]])[0][:120]
    m = re.search(r'Stopped after (\d+) ticks', open(path + '.log', errors='replace').read())
    return (int(m.group(1)) if m else None), ('' if m else 'no tick line')

def main():
    out = sys.argv[1]; flt = sys.argv[sys.argv.index('--filter') + 1] if '--filter' in sys.argv else None
    os.makedirs(os.path.join(out, 'progs'), exist_ok=True)
    rows = json.load(open(os.path.join(HERE, '..', 'isa', 'isa_spec.json')))['rows']
    base, _ = run(os.path.join(out, 'progs', 'BASE'), program([]))
    tsv = open(os.path.join(out, 'timing.tsv'), 'w')
    tsv.write('name\tgroup\tasm\tlatency_bundles\tmax_per_bundle\tticks_per_bundle\tmem_K5\tnote\n')
    for r in rows:
        if is_float(r) or (flt and not re.search(flt, r['name'])): continue
        nm = r['name'].replace('__apara_', ''); pp = os.path.join(out, 'progs', nm)
        lat = note = ''
        ci = chain_inst(r)
        if ci:
            t, e = run(pp + '.chain', program([[ci]] * N))
            lat = f'{(t - base) / N:.2f}' if t else ''; note += ('chain: ' + e) if e else ''
        mem = r['group'].startswith('mem')
        tpb = k5 = ''; K = 0; refused = []
        for k in (8, 4, 2, 1):                         # largest K the aligner accepts
            ws = [width_inst(r, i) for i in range(k)]
            if not all(ws): refused.append(f'{k}: registers'); continue
            t, e = run(pp + f'.width{k}', program([ws] * M))
            if t: K = k; tpb = f'{(t - base) / M:.2f}'; break
            refused.append(f'{k}: {e}')
        if refused: note += ' width refused ' + '; '.join(refused)
        if mem:
            w5 = [width_inst(r, i) for i in range(5)]
            if all(w5):
                t, e = run(pp + '.w5', program([w5] * M))
                k5 = f'{(t - base) / M:.2f}' if t else ('refused: ' + e)
        tsv.write(f"{nm}\t{r['group']}\t{r['asm']}\t{lat}\t{K}\t{tpb}\t{k5}\t{note.strip()}\n"); tsv.flush()
    print('base ticks', base, '->', os.path.join(out, 'timing.tsv'))

if __name__ == '__main__':
    main()
