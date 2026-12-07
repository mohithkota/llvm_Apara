# Task: write 1,000 small, varied, self-checking C programs

Please read this whole document before starting. You do not need to compile for any special target; just write
correct, portable C exactly to the rules below and pack the programs into a .tar file.

## 1. Purpose (short)
We need a large, varied collection of small integer compute programs (the kind found in embedded signal processing,
quantized machine learning, image processing, coding and general algorithms) to test compiler optimizations. Variety
matters more than cleverness. Every program must be correct C with NO undefined behaviour: we compare results against
a reference build of the same C.

## 2. What to deliver
One file `programs_1000.tar` (or batches `programs_0001_0100.tar`, ...) with one folder per program:
```
fz0001_<short_name>/
    fz0001_<short_name>.c            the program (sections 3-5)
    fz0001_<short_name>.inputs.json  the input values (section 4)
    fz0001_<short_name>.meta.json    what kind of program it is (section 6)
```
Names: `fz` + 4-digit number (0001-1000, unique) + `_` + 2-4 lowercase words joined by `_` (e.g. `fz0137_fir8_q15`).
Also put a top-level `INDEX.tsv` in the tar: `name <TAB> kind <TAB> types <TAB> patterns`.
Pack with `tar -cf programs_1000.tar INDEX.tsv fz*/`.

## 3. C rules (programs that break any rule are unusable for us)
1. ISO C11, ONE file each. Only these headers: `<stdint.h>`, `<stddef.h>`, `<limits.h>`.
   No `<stdio.h>` / printf, no malloc / free, no string.h functions (write loops), no math.h.
2. INTEGERS ONLY: no `float`, no `double`, no floating-point literals.
3. No compiler extensions: no `__builtin_*` (write the loop instead, e.g. for popcount / count zeros), no
   `__attribute__`, no `typeof`, no statement expressions, no case ranges (`case 1 ... 5`), no `__extension__`,
   no inline asm, no `_Thread_local`, no zero-length arrays, no nested functions.
4. No pointer <-> integer casts. Pointers into arrays are fine.
5. No reinterpreting memory: never read an array of one element type through a pointer of another type (no int array
   read as bytes or vice versa), no unions used to reinterpret bits.
6. Array sizes are compile-time constants (no variable-length arrays); no recursion (or at most a few levels); no
   `exit()`, `abort()`, `setjmp`.
7. NO UNDEFINED BEHAVIOUR for ANY input values:
   - no signed overflow: use `uint32_t` / `uint64_t` where values can wrap, or keep ranges provably small;
   - no shift by >= the type width, no left shift of negative values;
   - no out-of-bounds access (also no reading one element past the end);
   - no division / remainder by zero (guard divisors);
   - no uninitialised variables.
8. Small: < 250 lines; all arrays together <= 16 KB; the main computation runs roughly 2,000 - 200,000 basic
   operations (no tiny programs that finish in a few dozen operations, no long-running ones). Keep the generated code
   small (no huge hand-unrolled blocks).
9. Deterministic: no time, no library random; if pseudo-random data is needed inside, use a fixed integer LCG with
   unsigned types.

## 4. Program shape
```c
/* fz0137_fir8_q15: 8-tap FIR filter on int16 samples, Q15 coefficients, int64 accumulate, saturate to int16. */
#include <stdint.h>

#define N 256
#define TAPS 8

/* INPUTS: plain global declarations, NO initialiser, ONE per line (values come from the .inputs.json file) */
int16_t g_x[N];
int16_t g_h[TAPS];
int32_t g_shift;

/* OUTPUTS */
int16_t g_y[N];
int32_t g_checksum;

int main(void)
{
    int32_t sh = g_shift & 15;                    /* make inputs safe first: mask / clamp */

    /* KERNEL BEGIN */
    for (int i = 0; i < N; i++) {
        int64_t acc = 0;
        for (int k = 0; k < TAPS; k++) {
            int idx = i - k;
            int32_t xv = (idx >= 0) ? g_x[idx] : 0;
            acc += (int64_t)xv * g_h[k];
        }
        acc >>= sh;
        if (acc > 32767) acc = 32767;
        if (acc < -32768) acc = -32768;
        g_y[i] = (int16_t)acc;
    }
    /* KERNEL END */

    /* SELF-CHECK: recompute the result a DIFFERENT simple way; return nonzero on mismatch */
    uint32_t cs = 0;
    for (int i = 0; i < N; i++) {
        int64_t acc = 0;
        for (int k = 0; k <= i && k < TAPS; k++) acc += (int64_t)g_x[i - k] * g_h[k];
        acc >>= sh;
        acc = acc > 32767 ? 32767 : (acc < -32768 ? -32768 : acc);
        if (g_y[i] != (int16_t)acc) return 1;
        cs = cs * 31u + (uint16_t)g_y[i];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    return 0;
}
```
Rules:
- Exactly one `/* KERNEL BEGIN */` and one `/* KERNEL END */` comment inside `main`, around the main computation. Put
  the hot loops directly in `main` between the markers (helper functions allowed, but prefer the kernel in main).
- INPUT globals: no initialiser, one declaration per line, all present in .inputs.json. Make inputs safe before use
  (mask sizes, shifts, indices; guard divisors) so ANY input values are defined behaviour.
- In at least 30 % of programs, take a size or count from a scalar input (`int32_t g_n;` then
  `int n = (g_n & 255) + 1; if (n > N) n = N;`) so loop counts are not always constants.
- OUTPUT globals: the kernel's results, plus a checksum global.
- ONLY the main computation goes between the markers: no input setup, no reference computation, no checking there.
- SELF-CHECK after the kernel (after `KERNEL END`): recompute the expected result a different, simple way; `return 1` (or other nonzero)
  on mismatch, `return 0` when all match. Never print.
- Inputs must give MEANINGFUL work: avoid input values that make the computation trivial (e.g. all zeros).

### .inputs.json
A JSON object: one key per INPUT global; arrays as a list of integers of exactly the array length; scalars as one
integer. Values must fit the C type. Example:
```json
{"g_x": [1, -5, 300, "... 256 values ..."], "g_h": [1200, -3400, 9000, 16000, 16000, 9000, -3400, 1200], "g_shift": 15}
```
(Write the real values, not "..."). Use realistic ranges (pixels 0..255, int8 weights -128..127, int16 audio, small
counts) and include some edge values (0, min, max, negative) while staying free of undefined behaviour.

## 5. Variety (please follow these proportions)
| share | kind | examples |
|---|---|---|
| 25 % | quantized neural-network integer kernels | int8 dot products, dense layers (row / column major), conv1d / conv2d (padding, stride, dilation, depthwise, channels-first / last), pooling (max / avg, padding), requantization (multiply, shift, round, zero point, saturate), integer softmax / normalization, attention scores, embedding lookups + sums, activation lookup tables, argmax / top-k |
| 20 % | signal / image processing | FIR / IIR (int16 / int32, Q formats), moving averages, correlation, Sobel / blur / box filters with borders, histograms and equalization, thresholding, min / max windows, transpose / rotate / resize, integer colour conversion, integer butterflies |
| 15 % | bit manipulation / hashing / coding | popcount, parity, bit reverse, count leading / trailing zeros (as loops), CRC-8/16/32, FNV / multiply-xor hashes (unsigned), Adler / Fletcher checksums, bit packing / unpacking, RLE, base64-like encoding, Gray code, LFSRs |
| 15 % | general integer algorithms | sorts (insertion, shell, odd-even, counting, small sorting networks), binary search, string matching on byte arrays (KMP etc.), prefix sums, running min / max, union-find, small dynamic programming (edit distance, LCS, small knapsack), integer square root, GCD, small prime sieve |
| 10 % | integer linear algebra | matrix-vector, matrix-matrix (various loop orders, blocked), transpose, triangular solve with guarded division, outer products, symmetric rank-k updates, banded matrices |
| 10 % | control-heavy code | tokenizers on byte strings, small bytecode interpreters, fixed-format parsers, state machines, branchy decision trees, clamping-heavy code |
| 5 % | mixed pipelines | e.g. filter -> quantize -> histogram |
Vary across programs: element types (int8_t, uint8_t, int16_t, uint16_t, int32_t, uint32_t, int64_t, uint64_t and
mixtures), sizes (16 ... 4,096 elements), 1-D / 2-D / 3-D indexing, row vs column access, strides, reversed loops,
nesting depth 1-4, early exits, branches in loops, data-dependent indices (histograms, lookups), reductions (sum, min,
max, argmax), widening (8-bit * 8-bit -> 32-bit accumulate), narrowing with saturation. No near-duplicates (two
programs that differ only in a constant).

## 6. .meta.json
```json
{"name": "fz0137_fir8_q15", "kind": "signal", "types": ["int16_t", "int64_t"],
 "patterns": ["sum of products", "sliding window", "saturation", "border test"],
 "runtime_sizes": false, "description": "8-tap FIR on int16 with Q15 coefficients, saturating to int16"}
```
`kind`: one of ml, signal, bits, general, linalg, control, mixed. `patterns`: short phrases describing the loops (sum
of products, reduction, histogram / read-modify-write, table lookup, sliding window, border test, branch per element,
divide by a fixed value, bit fields, early exit, data-dependent index, ...).

## 7. Checklist before packing (every program)
- [ ] Allowed headers only; integers only; no extensions; no pointer<->integer casts; no type punning; no VLAs; no exit.
- [ ] No undefined behaviour for ANY inputs (inputs masked / clamped first; unsigned arithmetic where values can wrap).
- [ ] One KERNEL BEGIN / KERNEL END pair inside main around the hot loops.
- [ ] Input globals without initialiser, one per line, all in .inputs.json with correct length and range.
- [ ] Outputs + checksum written; self-check returns 0 on success, nonzero on mismatch.
- [ ] < 250 lines, <= 16 KB data, ~2,000 - 200,000 operations, meaningful (non-trivial) inputs.
- [ ] If you can run a C compiler: build each program with `gcc -std=c11 -Wall -Wextra -fsanitize=undefined,address`
      and a tiny harness that fills the input globals from the JSON and calls main; it must return 0 with no
      sanitizer report. (Optional but very valuable.)
Thank you!
