#!/usr/bin/env python3
"""canon_val.py IN.c OUT.c : the value test with CLEAN operands -- every integer-typed scalar macro call
ap_<op>_<t>(x, y, ...) with t in i4..i32 / u4..u32 gets its operands sign- (i) / zero- (u) extended from the width in
plain C first (identical on gcc and APARA). The macros' contract is clean operands; the ISA document and the simulator
disagree on dirty upper bits (2026-12-06, val_alu: ($i8) add of 0x8000000000000001: doc 3, simulator 0x8000...03)."""
import re, sys
s = open(sys.argv[1]).read()
W = {'i4': 4, 'i8': 8, 'i16': 16, 'i32': 32, 'u4': 4, 'u8': 8, 'u16': 16, 'u32': 32}
helpers = '\n'.join(f'static inline ap_word cn_{t}(ap_word v) {{ return {"(ap_word)((long long)((unsigned long long)v << " + str(64 - w) + ") >> " + str(64 - w) + ")" if t[0] == "i" else "(ap_word)((unsigned long long)v & 0x" + format((1 << w) - 1, "x") + "ULL)"}; }}' for t, w in W.items())
s = s.replace('#include <apara_c.h>\n', '#include <apara_c.h>\n' + helpers + '\n', 1)
def fix(m):
    name, t, args = m.group(1), m.group(2), m.group(3)
    if t not in W or name.startswith(('cast', 'vcast', 'ld', 'st', 'set', 'slice', 'pack')): return m.group(0)
    parts = [a.strip() for a in args.split(',')]
    # shift counts (second operand of shl / shr) and add-immediate constants stay as they are
    keep = {1} if name in ('shl', 'shr', 'addi') else set()
    return f'ap_{name}_{t}(' + ', '.join(p if k in keep else f'cn_{t}({p})' for k, p in enumerate(parts)) + ')'
s = re.sub(r'ap_([a-z]+(?:_[a-z]+)?)_((?:i|u)\d+)\(([^()]*)\)', fix, s)
open(sys.argv[2], 'w').write(s)
