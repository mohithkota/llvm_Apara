# gen.py: m055 Mix variants on top of W8b's copy. mode: V (serial lanes), VT (tree + load once), D ($dot)
import os, sys
B = os.path.dirname(os.path.abspath(__file__)); s = open(B + '/W8b.c').read()
mode = sys.argv[1]
old = s[s.index('    for (int p = 0; p < HW; p++) {\n        int32_t s = 0;'):s.index('    }\n    /* KERNEL END */')]
ch = [(c, 'fa', 77 * c) if c < 5 else (c, 'fb', 77 * (c - 5)) for c in range(8)]
def win(c, arr, base, g='g'):
    e0 = base; q0, sh = e0 // 4, e0 % 4
    a = f'(U)ap_ld_be64({arr} + 4 * ({q0} + {g}))'
    if sh == 0: return a
    b = f'(U)ap_ld_be64({arr} + 4 * ({q0 + 1} + {g}))'
    return f'(({a} << {16 * sh}) | ({b} >> {64 - 16 * sh}))'
L = ['    {', '        int16_t *fa = &Fa[0][0], *fb = &Fb[0][0];']
if mode in ('V', 'VT', 'V16', 'V16T'):
    lw = '16' if mode.startswith('V16') else '32'
    L.append('        for (int g = 0; g < 18; g++) {')
    terms = []
    for c, arr, base in ch:
        w = c - 3
        if w == 0: continue
        if lw == '32': L.append(f'            ap_u128 x{c} = ap_vcast_vi32_from_vi16((ap_word){win(c, arr, base)});')
        else: L.append(f'            ap_word x{c} = (ap_word){win(c, arr, base)};   /* range-proved: |sum| <= 6650 fits int16 lanes */')
        if lw == '16':
            W = '0x' + f'{w & 0xffff:04x}' * 4 + 'ULL'
            t = f'x{c}' if abs(w) == 1 else f'ap_vmul_vi16(x{c}, (ap_word){W})'
            terms.append((t, t, '-' if w == -1 else '+'))
        elif w == 1: terms.append((f'x{c}[0]', f'x{c}[1]', '+'))
        elif w == -1: terms.append((f'x{c}[0]', f'x{c}[1]', '-'))
        else:
            W = f'0x{(w & 0xffffffff):08x}{(w & 0xffffffff):08x}ULL'
            terms.append((f'ap_vmul_vi32(x{c}[0], (ap_word){W})', f'ap_vmul_vi32(x{c}[1], (ap_word){W})', '+'))
    def comb(ts, k):
        if mode in ('V', 'V16'):                                       # serial chain in channel order
            acc = None
            for t in ts:
                acc = (t[k] if t[2] == '+' else f'ap_vsub_vi32(0, {t[k]})') if acc is None else \
                      (f'ap_vadd_vi32({acc}, {t[k]})' if t[2] == '+' else f'ap_vsub_vi32({acc}, {t[k]})')
            return acc
        pos = [t[k] for t in ts if t[2] == '+']; neg = [t[k] for t in ts if t[2] == '-']   # balanced tree
        def tree(xs):
            while len(xs) > 1: xs = [f'ap_vadd_vi32({xs[i]}, {xs[i + 1]})' if i + 1 < len(xs) else xs[i] for i in range(0, len(xs), 2)]
            return xs[0]
        r = tree(pos)
        return f'ap_vsub_vi32({r}, {tree(neg)})' if neg else r
    if lw == '16':
        L.append(f'            U r = (U){comb(terms, 0)};'.replace('vi32', 'vi16'))
        L.append('            Mix[4 * g] = (int16_t)(r >> 48); Mix[4 * g + 1] = (int16_t)(r >> 32); Mix[4 * g + 2] = (int16_t)(r >> 16); Mix[4 * g + 3] = (int16_t)r;')
    else:
      L.append(f'            ap_st_u64(&Mix[4 * g], {comb(terms, 0)});')
      L.append(f'            ap_st_u64(&Mix[4 * g + 2], {comb(terms, 1)});')
    L.append('        }')
    L.append('        for (int p = 72; p < HW; p++) { int32_t s = 0; for (int c = 0; c < CO; c++) s += Cat[c][p] * (c - 3); Mix[p] = s; }')
elif mode == 'D':                                             # $dot over channels: pack 4 channels of a pixel per word
    L += ['        const ap_word W0 = (ap_word)0xFFFDFFFEFFFF0000ULL, W1 = (ap_word)0x0001000200030004ULL;  /* -3 -2 -1 0 | 1 2 3 4 */',
          '        for (int p = 0; p < HW; p++) {',
          '            U a = ((U)(uint16_t)Cat[0][p] << 48) | ((U)(uint16_t)Cat[1][p] << 32) | ((U)(uint16_t)Cat[2][p] << 16) | (U)(uint16_t)Cat[3][p];',
          '            U b = ((U)(uint16_t)Cat[4][p] << 48) | ((U)(uint16_t)Cat[5][p] << 32) | ((U)(uint16_t)Cat[6][p] << 16) | (U)(uint16_t)Cat[7][p];',
          '            Mix[p] = (int32_t)ap_dot_acc_vi16(ap_dot_vi16((ap_word)a, W0), (ap_word)b, W1);',
          '        }']
L.append('    }\n')
open(B + f'/W{mode}.c', 'w').write(s.replace(old, '\n'.join(L)))
