#!/usr/bin/env python3
"""split_val.py FLAT.c OUTDIR K : split a flat value test whose main() is too big for IMEM into parts of K test loops.
The T_* name lists are expanded with the C preprocessor (apara_c.h left out, so every ap_* macro call stays a call);
each part keeps all declarations + val_inputs() and runs K of the original loops. Same oracle rule: every result array
is an output global compared word by word with gcc (arrays a part does not fill stay 0 on both sides)."""
import os, re, subprocess, sys
src, out, K = sys.argv[1], sys.argv[2], int(sys.argv[3])
txt = open(src).read().replace('#include <apara_c.h>', '')
pp = subprocess.run(['gcc', '-E', '-P', '-x', 'c', '-'], input=txt, capture_output=True, text=True, check=True).stdout
i = pp.index('int main(void) {'); head, body = pp[:i], pp[i + len('int main(void) {'):]
body = body[:body.rindex('return 0;')]
body = body.replace('val_inputs();', '')
loops = [x.strip() for x in re.split(r'(?=for \(int i = 0; i < 8; i\+\+\))', body) if x.strip()]
os.makedirs(out, exist_ok=True); base = os.path.basename(src)[:-2]; n = 0
for k in range(0, len(loops), K):
    n += 1
    with open(os.path.join(out, f'{base}_p{n:02d}.c'), 'w') as f:
        f.write('#include <apara_c.h>\n' + head + 'int main(void) {\n  val_inputs();\n  ' + '\n  '.join(loops[k:k + K]) + '\n  return 0;\n}\n')
print(f'{base}: {len(loops)} loops -> {n} parts of <= {K}')
