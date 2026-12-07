#!/usr/bin/env python3
"""align_audit.py RUNDIR : every EXECUTED load / store must be aligned to its size (APARA ISA: aligned accesses only).

2026-12-06 (owner: "make sure the tools work according to APARA"). The harness checker (t1/wide_align_check.py) looks at
16 / 32-byte accesses only; the simulator is known to check alignment incompletely (bit 0 only for 32-byte transfers).
This audit covers EVERY size: the size comes from the instruction's type in the program (m.aligned.mcode, pc = label
pc + slot), the address from the simulator's verbose RunLog (`$ld base off -> ...`, `$st base off v.. ->`), address =
low32(base) + off (post-increment loads: the index before the increment). Prints one summary line:
  ALIGN ok <n accesses> (by size ...)   or   ALIGN FAIL <k> of <n>: first examples
"""
import gzip, os, re, sys, collections
SIZE = {'i8': 1, 'u8': 1, 'f8': 1, 'i16': 2, 'u16': 2, 'f16': 2, 'i32': 4, 'u32': 4, 'f32': 4,
        'i64': 8, 'u64': 8, 'f64': 8, 'u128': 16, 'u256': 32}

def pcs(mcode):
    """pc of every slot: a label line carries `// pc=0x..`; every line between `||` and `;` is one slot (incl. $null)"""
    out, pc, inb, slot = {}, None, False, 0
    for l in open(mcode, errors='replace'):
        m = re.search(r'// pc=0x([0-9a-f]+)', l)
        if m: pc = int(m.group(1), 16); slot = 0; continue
        t = l.strip()
        if t.startswith('||'): inb = True; continue
        if t.startswith(';'): inb = False; continue
        if not inb or not t or pc is None: continue
        m = re.match(r'\$(ld|st)\s+\(\$(\w+)\)', t)
        if m and m.group(2) in SIZE: out[pc + slot] = (m.group(1), SIZE[m.group(2)], t)
        slot += 1
    return out

def main():
    run = sys.argv[1]; P = pcs(os.path.join(run, 'm.aligned.mcode'))
    n = 0; bad = []; by = collections.Counter(); mism = 0
    with gzip.open(os.path.join(run, 'm.log.gz'), 'rt', errors='replace') as f:
        for line in f:
            m = re.match(r'RunLog\[\d+\]: (0x[0-9a-f]+) (\$ld|\$st)\s+(\S+)\s+(\S+)', line)
            if not m: continue
            pc = int(m.group(1), 16)
            if pc not in P: continue
            op, size, txt = P[pc]
            if ('$' + op) != m.group(2): mism += 1; continue      # self-check: log kind must match the mapped instruction
            base, off = int(m.group(3), 16) & 0xffffffff, int(m.group(4), 16) & 0xffffffff
            if base & 0x80000000: base -= 1 << 32
            if off & 0x80000000: off -= 1 << 32
            a = base + off; n += 1; by[size] += 1
            if a % size: bad.append(f'pc {hex(pc)} {txt.split(";")[0].strip()[:40]} addr {a} (size {size})')
    sz = ' '.join(f'{k}B:{v}' for k, v in sorted(by.items()))
    if mism:
        print(f'ALIGN TOOL-ERROR: {mism} executed accesses whose kind (ld/st) differs from the mapped instruction'); sys.exit(2)
    if bad:
        print(f'ALIGN FAIL {len(bad)} of {n} ({sz}): ' + '; '.join(bad[:4])); sys.exit(1)
    print(f'ALIGN ok {n} ({sz})')

if __name__ == '__main__':
    main()
