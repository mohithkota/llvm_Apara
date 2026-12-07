/* apara.h -- the APARA C API for the LLVM path (clang --target=apara -include apara.h).
 *
 * Same names and signatures as production (compiler/golden_stubs.h is the gcc reference; this file is written
 * separately from the ISA semantics, isa.txt / APARA_ISA_VERIFIED.md, so a PASS compares two implementations).
 * - vi8_t .. vu32_t: production's packed-array markers; for the C semantics they are the plain element types.
 * - Element-wise $v + - * use packed vector types, so LLVM selects the target's VADD / VSUB / VMUL (lane order does
 *   not matter for element-wise ops). The other intrinsics are plain C for now (correct, not yet one instruction:
 *   ISA_TO_LLVM.md A1/A3/A4 map them to $slice / $vreduce / $dot).
 * Everything is static inline: a program's own prototype (`long long __vadd_vi8(long long, long long);`) after
 * this definition keeps internal linkage (C11 6.2.2p4), and no call to an undefined function is left behind.
 */
#ifndef APARA_H
#define APARA_H

typedef unsigned char  vu8_t;
typedef signed char    vi8_t;
typedef unsigned short vu16_t;
typedef short          vi16_t;
typedef unsigned int   vu32_t;
typedef int            vi32_t;
/* production's prelude names for float data: declared so a program using them gets production's refusal
   ("`vf32_t` is `float`: floating-point types are not supported"); every use is refused by the subset check */
typedef float          float32_t;
typedef double         float64_t;
typedef float          vf32_t;

#define __APARA_FN static inline __attribute__((always_inline, unused))
typedef unsigned long long __apara_u64;

/* Stage 0 input marker: ends the input-building part of main; no code. */
__APARA_FN void apara_inputs_done(void) { }
/* explicit no-op (production emits a $null slot; no effect on results) */
__APARA_FN void __nop(void) { }

/* ---- scalar ALU without a C operator ---- */
__APARA_FN long long __nand(long long a, long long b) { return ~(a & b); }
__APARA_FN long long __nor (long long a, long long b) { return ~(a | b); }
__APARA_FN long long __xnor(long long a, long long b) { return ~(a ^ b); }

/* ---- $cmov: rd = rs1 if (test cond 0), else rd keeps its value (the false value) ---- */
__APARA_FN int __cmov_gt(int t, int x, int y) { return t >  0 ? x : y; }
__APARA_FN int __cmov_lt(int t, int x, int y) { return t <  0 ? x : y; }
__APARA_FN int __cmov_eq(int t, int x, int y) { return t == 0 ? x : y; }
__APARA_FN int __cmov_ne(int t, int x, int y) { return t != 0 ? x : y; }
__APARA_FN int __cmov_ge(int t, int x, int y) { return t >= 0 ? x : y; }
__APARA_FN int __cmov_le(int t, int x, int y) { return t <= 0 ? x : y; }

/* ---- bit-field helpers ---- */
__APARA_FN __apara_u64 __apara_mask(int n) { return n >= 64 ? ~0ULL : ((1ULL << n) - 1); }
/* $pack: first source in the high field, second in the low field; one source when result = word width */
__APARA_FN long long __pack(long long a, long long b, int result_nbits, int word_nbits) {
    if (result_nbits / word_nbits <= 1) return a;
    __apara_u64 m = __apara_mask(word_nbits);
    return (long long)((((__apara_u64)a & m) << word_nbits) | ((__apara_u64)b & m));
}
/* $slice: rs[hi:lo], zero-extended */
__APARA_FN long long __slice(long long x, int hi, int lo) {
    return (long long)(((__apara_u64)x >> lo) & __apara_mask(hi - lo + 1));
}

/* ---- $ld / $st ($u128 / $u256): 2 / 4 consecutive words in ONE instruction ----
 * The quad / pair is an LLVM vector type the APARA target has as a register quad / pair (v4i64 / v2i64), so LLVM
 * optimises and schedules these like any load / store. Contract (as production, and the ISA: aligned accesses only):
 * __ld*: the SOURCE is 32 / 16-byte aligned -> one $ld ($u256 / $u128); __st*: the DESTINATION is aligned -> one
 * $st. The other side is only assumed 8-byte aligned (word moves unless llc proves more). */
typedef long long __apara_q  __attribute__((vector_size(32)));               /* aligned 32 */
typedef long long __apara_qu __attribute__((vector_size(32), aligned(8)));
typedef long long __apara_p  __attribute__((vector_size(16)));               /* aligned 16 */
typedef long long __apara_pu __attribute__((vector_size(16), aligned(8)));
#ifndef __APARA_WIDE_SCALAR
__APARA_FN void __ld128(long long *d, long long *s) { *(__apara_pu *)d = *(const __apara_p *)s; }
__APARA_FN void __ld256(long long *d, long long *s) { *(__apara_qu *)d = *(const __apara_q *)s; }
__APARA_FN void __st128(long long *d, long long *s) { *(__apara_p *)d = *(const __apara_pu *)s; }
__APARA_FN void __st256(long long *d, long long *s) { *(__apara_q *)d = *(const __apara_qu *)s; }
#else   /* measurement only: the old word-by-word form */
__APARA_FN void __ld128(long long *d, long long *s) { for (int i = 0; i < 2; i++) d[i] = s[i]; }
__APARA_FN void __ld256(long long *d, long long *s) { for (int i = 0; i < 4; i++) d[i] = s[i]; }
__APARA_FN void __st128(long long *d, long long *s) { for (int i = 0; i < 2; i++) d[i] = s[i]; }
__APARA_FN void __st256(long long *d, long long *s) { for (int i = 0; i < 4; i++) d[i] = s[i]; }
#endif

/* ---- $v + - * (and $replicate: rs2's low lane broadcast), modulo the lane width ---- */
typedef signed char __apara_v8  __attribute__((vector_size(8)));
typedef short       __apara_v16 __attribute__((vector_size(8)));
typedef int         __apara_v32 __attribute__((vector_size(8)));
#define __APARA_VOPS(W, V, E)                                                                                        \
    __APARA_FN long long __vadd_vi##W(long long a, long long b) { return (long long)((V)a + (V)b); }               \
    __APARA_FN long long __vadd_vu##W(long long a, long long b) { return (long long)((V)a + (V)b); }               \
    __APARA_FN long long __vsub_vi##W(long long a, long long b) { return (long long)((V)a - (V)b); }               \
    __APARA_FN long long __vsub_vu##W(long long a, long long b) { return (long long)((V)a - (V)b); }               \
    __APARA_FN long long __vmul_vi##W(long long a, long long b) {                                                   \
        return (long long)((V)a * (V)b); }                                                                          \
    __APARA_FN long long __vmul_vu##W(long long a, long long b) {                                                   \
        return (long long)((V)a * (V)b); }                                                                          \
    __APARA_FN long long __vadd_vi##W##_rep(long long a, long long b) { return (long long)((V)a + (E)b); }          \
    __APARA_FN long long __vadd_vu##W##_rep(long long a, long long b) { return (long long)((V)a + (E)b); }
/* vector * wraps per lane (two's complement): unsigned lane types avoid signed-overflow UB in the multiply */
typedef unsigned char  __apara_uv8  __attribute__((vector_size(8)));
typedef unsigned short __apara_uv16 __attribute__((vector_size(8)));
typedef unsigned int   __apara_uv32 __attribute__((vector_size(8)));
__APARA_VOPS(8,  __apara_uv8,  unsigned char)
__APARA_VOPS(16, __apara_uv16, unsigned short)
__APARA_VOPS(32, __apara_uv32, unsigned int)
#undef __APARA_VOPS

/* ---- lane i (any order: reductions are order-free), sign- or zero-extended ---- */
__APARA_FN long long __apara_lane(long long a, int i, int w, int is_unsigned) {
    __apara_u64 e = ((__apara_u64)a >> (i * w)) & __apara_mask(w);
    if (is_unsigned) return (long long)e;
    return (long long)((e ^ (1ULL << (w - 1))) - (1ULL << (w - 1)));       /* sign-extend from bit w-1 */
}

/* ---- $vreduce + / max / min / * ---- */
__APARA_FN long long __apara_rsum(long long a, int w, int u) {
    __apara_u64 s = 0; for (int i = 0; i < 64 / w; i++) s += (__apara_u64)__apara_lane(a, i, w, u); return (long long)s;
}
__APARA_FN long long __apara_rmax(long long a, int w, int u) {
    long long m = __apara_lane(a, 0, w, u);
    for (int i = 1; i < 64 / w; i++) { long long e = __apara_lane(a, i, w, u); if (e > m) m = e; }
    return m;
}
__APARA_FN long long __apara_rmin(long long a, int w, int u) {
    long long m = __apara_lane(a, 0, w, u);
    for (int i = 1; i < 64 / w; i++) { long long e = __apara_lane(a, i, w, u); if (e < m) m = e; }
    return m;
}
__APARA_FN long long __apara_rmul(long long a, int w, int u) {
    __apara_u64 p = 1; for (int i = 0; i < 64 / w; i++) p *= (__apara_u64)__apara_lane(a, i, w, u); return (long long)p;
}
#define __APARA_RED(W)                                                                                               \
    __APARA_FN long long __vreduce_vi##W(long long a)     { return __apara_rsum(a, W, 0); }                         \
    __APARA_FN long long __vreduce_vu##W(long long a)     { return __apara_rsum(a, W, 1); }                         \
    __APARA_FN long long __vreduce_max_vi##W(long long a) { return __apara_rmax(a, W, 0); }                         \
    __APARA_FN long long __vreduce_max_vu##W(long long a) { return __apara_rmax(a, W, 1); }                         \
    __APARA_FN long long __vreduce_min_vi##W(long long a) { return __apara_rmin(a, W, 0); }                         \
    __APARA_FN long long __vreduce_min_vu##W(long long a) { return __apara_rmin(a, W, 1); }
__APARA_RED(8)
__APARA_RED(16)
__APARA_RED(32)
#undef __APARA_RED
__APARA_FN long long __vreduce_mul_vi32(long long a) { return __apara_rmul(a, 32, 0); }
__APARA_FN long long __vreduce_mul_vu32(long long a) { return __apara_rmul(a, 32, 1); }

/* ---- $dot [$accumulate]: sum of lane products (lanes extended first), 64-bit ---- */
#ifndef __APARA_WIDE_SCALAR
/* one instruction each: llc turns these `const` (side-effect free) functions into $dot / $dot $accumulate */
long long __apara_dot_vi8(long long, long long) __attribute__((const));
long long __apara_dot_vu8(long long, long long) __attribute__((const));
long long __apara_dot_vi16(long long, long long) __attribute__((const));
long long __apara_dot_vu16(long long, long long) __attribute__((const));
long long __apara_dot_acc_vi8(long long, long long, long long) __attribute__((const));
long long __apara_dot_acc_vu8(long long, long long, long long) __attribute__((const));
long long __apara_dot_acc_vi16(long long, long long, long long) __attribute__((const));
long long __apara_dot_acc_vu16(long long, long long, long long) __attribute__((const));
__APARA_FN long long __dot_vi8 (long long a, long long b) { return __apara_dot_vi8(a, b); }
__APARA_FN long long __dot_vu8 (long long a, long long b) { return __apara_dot_vu8(a, b); }
__APARA_FN long long __dot_vi16(long long a, long long b) { return __apara_dot_vi16(a, b); }
__APARA_FN long long __dot_vu16(long long a, long long b) { return __apara_dot_vu16(a, b); }
__APARA_FN long long __dot_acc_vi8 (long long c, long long a, long long b) { return __apara_dot_acc_vi8(c, a, b); }
__APARA_FN long long __dot_acc_vu8 (long long c, long long a, long long b) { return __apara_dot_acc_vu8(c, a, b); }
__APARA_FN long long __dot_acc_vi16(long long c, long long a, long long b) { return __apara_dot_acc_vi16(c, a, b); }
__APARA_FN long long __dot_acc_vu16(long long c, long long a, long long b) { return __apara_dot_acc_vu16(c, a, b); }
/* 16 x u8: a and b are 16-byte aligned (production's contract: $ld ($u128)); $dot on the low words, then
 * $dot $accumulate on the high words (production's verified two-instruction form) */
__APARA_FN long long __dot128_direct_vu8(unsigned char *a, unsigned char *b) {
    __apara_p A = *(const __apara_p *)a, B = *(const __apara_p *)b;
    return __apara_dot_acc_vu8(__apara_dot_vu8(A[0], B[0]), A[1], B[1]);
}
__APARA_FN long long __dot128_vu8(long long alo, long long ahi, long long blo, long long bhi) {
    return __apara_dot_acc_vu8(__apara_dot_vu8(alo, blo), ahi, bhi);
}
#else   /* measurement only: the lane-by-lane C form */
__APARA_FN long long __apara_dot(long long a, long long b, int w, int u) {
    __apara_u64 s = 0;
    for (int i = 0; i < 64 / w; i++) s += (__apara_u64)__apara_lane(a, i, w, u) * (__apara_u64)__apara_lane(b, i, w, u);
    return (long long)s;
}
__APARA_FN long long __dot_vi8 (long long a, long long b) { return __apara_dot(a, b, 8,  0); }
__APARA_FN long long __dot_vu8 (long long a, long long b) { return __apara_dot(a, b, 8,  1); }
__APARA_FN long long __dot_vi16(long long a, long long b) { return __apara_dot(a, b, 16, 0); }
__APARA_FN long long __dot_vu16(long long a, long long b) { return __apara_dot(a, b, 16, 1); }
__APARA_FN long long __dot_acc_vi8 (long long c, long long a, long long b) { return (long long)((__apara_u64)c + (__apara_u64)__apara_dot(a, b, 8,  0)); }
__APARA_FN long long __dot_acc_vu8 (long long c, long long a, long long b) { return (long long)((__apara_u64)c + (__apara_u64)__apara_dot(a, b, 8,  1)); }
__APARA_FN long long __dot_acc_vi16(long long c, long long a, long long b) { return (long long)((__apara_u64)c + (__apara_u64)__apara_dot(a, b, 16, 0)); }
__APARA_FN long long __dot_acc_vu16(long long c, long long a, long long b) { return (long long)((__apara_u64)c + (__apara_u64)__apara_dot(a, b, 16, 1)); }
__APARA_FN long long __dot128_direct_vu8(unsigned char *a, unsigned char *b) {
    long long s = 0; for (int i = 0; i < 16; i++) s += (long long)a[i] * (long long)b[i]; return s;
}
__APARA_FN long long __dot128_vu8(long long alo, long long ahi, long long blo, long long bhi) {
    return __apara_dot(alo, blo, 8, 1) + __apara_dot(ahi, bhi, 8, 1);
}

#endif
/* ---- scalar $abs / max / min (expanded by LLVM: scalar $max / $min are illegal on the simulator, B1) ---- */
__APARA_FN long long __abs(long long x) { return x < 0 ? -x : x; }
__APARA_FN int __abs_i32(int x) { return x < 0 ? -x : x; }
__APARA_FN long long __max(long long a, long long b) { return a > b ? a : b; }
__APARA_FN long long __min(long long a, long long b) { return a < b ? a : b; }
__APARA_FN int __max_i32(int a, int b) { return a > b ? a : b; }
__APARA_FN int __min_i32(int a, int b) { return a < b ? a : b; }

#undef __APARA_FN
#endif
