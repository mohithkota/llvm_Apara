#!/usr/bin/env python3
"""cmov_probe.py OUTDIR : what the SIMULATOR does with a dirty TEST value in $cmov (rd = (test cond 0) ? x : old), for
every integer cmov row of isa/isa_spec.json (hand mcode, no compiler). Candidate rules: test transform in
{raw, sx, zx, sxo} x comparison {signed, unsigned} -- the matching ones are printed (cmov_rules.tsv)."""
import json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dirty_probe as DP
OLD, X = 0x1111, 0x2222
TESTS = [0x8000000000000081, 0x0123456789abcdef, 0x8000000000000000, 0x00000000000000ff, 0x7fffffffffff0001,
         0xffffffffffff0000, 0x3, 0x0]
def main():
    out = sys.argv[1]; os.makedirs(out, exist_ok=True)
    rows = [r for r in json.load(open(os.path.join(DP.HERE, '..', 'isa', 'isa_spec.json')))['rows']
            if r['group'] == 'cmov' and not re.search(r'\(\$f', r['asm'])]
    CMP = {'==': lambda v: v == 0, '!=': lambda v: v != 0, '>': lambda v: v > 0, '<': lambda v: v < 0,
           '>=': lambda v: v >= 0, '<=': lambda v: v <= 0}
    tsv = open(os.path.join(out, 'cmov_rules.tsv'), 'w'); tsv.write('cmov\ttype\tmatching rules\tobserved\n')
    for r in rows:
        m = re.match(r'\$cmov \? \(\$(\w)(\d+)\) \$rt (\S+) \$rd \$rs1', r['asm'])
        if not m: continue
        sgn, w, cond = m.group(1), int(m.group(2)), m.group(3)
        cases = []
        for t in TESTS:   # r1 = test, r2 = x, r3 = old (preset); the probe's program sets r1 / r2 from (a, b)
            asm = r['asm'].replace('$rt', '$r1').replace('$rd', '$r3').replace('$rs1', '$r2')
            cases.append((asm, t, X))
        # preset r3 = OLD before each cmov: prepend the sets into the asm slot
        cases = [('\n;\n||\n    '.join(DP.sets(3, OLD)) + '\n;\n||\n    ' + a, t, x) for a, t, x in cases]
        got, e = DP.run(os.path.join(out, r['name'].replace('__apara_', '')), cases)
        match = []
        for tn, tf in DP.TR.items():
            for cmpn in ('signed', 'unsigned'):
                ok = all((X if CMP[cond](DP.s64(tf(t, w)) if cmpn == 'signed' else tf(t, w)) else OLD) == g
                         for t, g in zip(TESTS, got))
                if ok: match.append(f'{tn},{cmpn}')
        tsv.write(f"{cond}\t{sgn}{w}\t{' | '.join(match) or 'NONE'}\t{' '.join(hex(g) for g in got)}{('  ' + e) if e else ''}\n")
    tsv.close(); print(open(os.path.join(out, 'cmov_rules.tsv')).read())
if __name__ == '__main__':
    main()
