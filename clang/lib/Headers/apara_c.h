/* apara_c.h -- APARA-C: every APARA instruction x data type as a C name ap_<op>_<type> (branch apara-c-macros-20261205).
 * The algorithm stays C; the operations are these names, each EXACTLY one APARA instruction (__builtin_apara_* ->
 * int_apara_* -> APARAMacroInstrs.td). Registers are 64-bit `ap_word`; pairs / quads ap_u128 / ap_u256 ([0] = first
 * register). gcc builds the reference with compiler/include/apara_c.h (same names, documented meaning in C).
 * Coverage list and excluded forms (wrong value / crash / refused on the hardware): llvm/utils/apara-macros/isa/. */
#ifndef APARA_C_H
#define APARA_C_H
typedef long long ap_word;
typedef long long ap_u128 __attribute__((vector_size(16)));
typedef long long ap_u256 __attribute__((vector_size(32)));
#define AP__FN static __inline__ __attribute__((always_inline, unused))
#define AP_INT(M, op) M(op, i8) M(op, i16) M(op, i32) M(op, i64) M(op, u8) M(op, u16) M(op, u32) M(op, u64) M(op, i4) M(op, u4)
#define AP_FLT(M, op) M(op, f4) M(op, f8) M(op, f16) M(op, f32) M(op, f64)
#define AP_VEC(M, op) M(op, vi4) M(op, vi8) M(op, vi16) M(op, vi32) M(op, vu4) M(op, vu8) M(op, vu16) M(op, vu32) \
                      M(op, vf4) M(op, vf8) M(op, vf16) M(op, vf32)
#define AP_VEC3(M, op) M(op, vi8) M(op, vi16) M(op, vi32) M(op, vu8) M(op, vu16) M(op, vu32) \
                       M(op, vf4) M(op, vf8) M(op, vf16) M(op, vf32)
#define AP_IVEC(M, op) M(op, vi4) M(op, vi8) M(op, vi16) M(op, vi32) M(op, vu4) M(op, vu8) M(op, vu16) M(op, vu32)
#define AP_R1(op, t) AP__FN ap_word ap_##op##_##t(ap_word a) { return __builtin_apara_##op##_##t(a); }
#define AP_R2(op, t) AP__FN ap_word ap_##op##_##t(ap_word a, ap_word b) { return __builtin_apara_##op##_##t(a, b); }
#define AP_R3(op, t) AP__FN ap_word ap_##op##_##t(ap_word a, ap_word b, ap_word c) { return __builtin_apara_##op##_##t(a, b, c); }
/* scalar ALU */
AP_INT(AP_R2, add) AP_INT(AP_R2, sub) AP_INT(AP_R2, mul) AP_INT(AP_R2, div) AP_INT(AP_R2, or) AP_INT(AP_R2, and)
AP_INT(AP_R2, xor) AP_INT(AP_R2, nor) AP_INT(AP_R2, nand) AP_INT(AP_R2, xnor) AP_INT(AP_R2, shl) AP_INT(AP_R2, shr)
AP_FLT(AP_R2, add) AP_FLT(AP_R2, sub) AP_FLT(AP_R2, mul)
AP_R2(div, f32) AP_R2(div, f64) AP_R1(fsqrt, f32) AP_R1(fsqrt, f64)
#define ap_addi_i8(a, i) __builtin_apara_addi_i8((a), (i))
#define ap_addi_i16(a, i) __builtin_apara_addi_i16((a), (i))
#define ap_addi_i32(a, i) __builtin_apara_addi_i32((a), (i))
#define ap_addi_i64(a, i) __builtin_apara_addi_i64((a), (i))
#define ap_addi_u8(a, i) __builtin_apara_addi_u8((a), (i))
#define ap_addi_u16(a, i) __builtin_apara_addi_u16((a), (i))
#define ap_addi_u32(a, i) __builtin_apara_addi_u32((a), (i))
#define ap_addi_u64(a, i) __builtin_apara_addi_u64((a), (i))
#define ap_addi_i4(a, i) __builtin_apara_addi_i4((a), (i))
#define ap_addi_u4(a, i) __builtin_apara_addi_u4((a), (i))
/* $v + - * [$replicate], $vreduce, $dot [$accumulate], $abs */
AP_VEC3(AP_R2, vadd) AP_VEC3(AP_R2, vsub) AP_VEC3(AP_R2, vmul)
AP_VEC3(AP_R2, vadd_rep) AP_VEC3(AP_R2, vsub_rep) AP_VEC3(AP_R2, vmul_rep)
AP_VEC(AP_R1, vreduce_add) AP_VEC(AP_R1, vreduce_max) AP_VEC(AP_R1, vreduce_min)
AP_R1(vreduce_mul, vi32) AP_R1(vreduce_mul, vu32) AP_R1(vreduce_mul, vf32)
AP_VEC(AP_R2, dot) AP_IVEC(AP_R3, dot_acc)
AP_VEC(AP_R1, abs) AP_R1(abs, u4) AP_R1(abs, u8) AP_R1(abs, u16) AP_R1(abs, u32) AP_FLT(AP_R1, abs)
/* scalar $cast <dest> from <src> */
#define AP_CD(s, d) AP__FN ap_word ap_cast_##d##_from_##s(ap_word a) { return __builtin_apara_cast_##d##_from_##s(a); }
#define AP_CS(s) AP_CD(s, i8) AP_CD(s, i16) AP_CD(s, i32) AP_CD(s, i64) AP_CD(s, u8) AP_CD(s, u16) AP_CD(s, u32) \
                 AP_CD(s, u64) AP_CD(s, f4) AP_CD(s, f8) AP_CD(s, f16) AP_CD(s, f32) AP_CD(s, f64)
AP_CS(i8) AP_CS(i16) AP_CS(i32) AP_CS(i64) AP_CS(u8) AP_CS(u16) AP_CS(u32) AP_CS(u64) AP_CS(i4) AP_CS(u4)
AP_CS(f4) AP_CS(f8) AP_CS(f16) AP_CS(f32) AP_CS(f64)
/* vector $cast: same width, widening (-> pair), narrowing (pair -> 1) */
#define AP_VS(fd, fs, w) AP__FN ap_word ap_vcast_##fd##w##_from_##fs##w(ap_word a) { return __builtin_apara_vcast_##fd##w##_from_##fs##w(a); }
#define AP_VW(fd, fs, a, b) \
  AP__FN ap_u128 ap_vcast_##fd##b##_from_##fs##a(ap_word x) { return __builtin_apara_vcast_##fd##b##_from_##fs##a(x); } \
  AP__FN ap_word ap_vcast_##fd##a##_from_##fs##b(ap_word x, ap_word y) { return __builtin_apara_vcast_##fd##a##_from_##fs##b(x, y); }
#define AP_VC(fd, fs) AP_VS(fd, fs, 4) AP_VS(fd, fs, 8) AP_VS(fd, fs, 16) AP_VS(fd, fs, 32) \
                      AP_VW(fd, fs, 4, 8) AP_VW(fd, fs, 8, 16) AP_VW(fd, fs, 16, 32)
AP_VC(vi, vi) AP_VC(vi, vu) AP_VC(vi, vf) AP_VC(vu, vi) AP_VC(vu, vu) AP_VC(vu, vf) AP_VC(vf, vi) AP_VC(vf, vu) AP_VC(vf, vf)
/* memory: typed element at an address; ldpi: value = [base + index ++n], index advances n elements (macro: n is a constant) */
#define AP_MEM(t) AP__FN ap_word ap_ld_##t(const void *p) { return __builtin_apara_ld_##t(p); } \
                  AP__FN void ap_st_##t(void *p, ap_word v) { __builtin_apara_st_##t(p, v); }
AP_MEM(i8) AP_MEM(i16) AP_MEM(i32) AP_MEM(i64) AP_MEM(u8) AP_MEM(u16) AP_MEM(u32) AP_MEM(u64)
AP_MEM(f8) AP_MEM(f16) AP_MEM(f32) AP_MEM(f64)
#define ap_ldpi_i8(p, ix, n) __builtin_apara_ldpi_i8((p), (ix), (n))
#define ap_ldpi_i16(p, ix, n) __builtin_apara_ldpi_i16((p), (ix), (n))
#define ap_ldpi_i32(p, ix, n) __builtin_apara_ldpi_i32((p), (ix), (n))
#define ap_ldpi_i64(p, ix, n) __builtin_apara_ldpi_i64((p), (ix), (n))
#define ap_ldpi_u8(p, ix, n) __builtin_apara_ldpi_u8((p), (ix), (n))
#define ap_ldpi_u16(p, ix, n) __builtin_apara_ldpi_u16((p), (ix), (n))
#define ap_ldpi_u32(p, ix, n) __builtin_apara_ldpi_u32((p), (ix), (n))
#define ap_ldpi_u64(p, ix, n) __builtin_apara_ldpi_u64((p), (ix), (n))
#define ap_ldpi_f8(p, ix, n) __builtin_apara_ldpi_f8((p), (ix), (n))
#define ap_ldpi_f16(p, ix, n) __builtin_apara_ldpi_f16((p), (ix), (n))
#define ap_ldpi_f32(p, ix, n) __builtin_apara_ldpi_f32((p), (ix), (n))
#define ap_ldpi_f64(p, ix, n) __builtin_apara_ldpi_f64((p), (ix), (n))
/* big-endian words from a byte array (the legal word load: aligned address, APARA memory is big-endian) */
AP__FN ap_word ap_ld_be64(const void *p) { return __builtin_apara_ld_u64(p); }
AP__FN ap_word ap_ld_be32(const void *p) { return __builtin_apara_ld_u32(p); }
AP__FN ap_u128 ap_ld_u128(const void *p) { return __builtin_apara_ld_u128(p); }
AP__FN void ap_st_u128(void *p, ap_u128 v) { __builtin_apara_st_u128(p, v); }
AP__FN ap_u256 ap_ld_u256(const void *p) { return __builtin_apara_ld_u256(p); }
AP__FN void ap_st_u256(void *p, ap_u256 v) { __builtin_apara_st_u256(p, v); }
/* untyped */
#define ap_set(idx, imm) __builtin_apara_set((idx), (imm))
#define ap_slice(x, hi, lo) __builtin_apara_slice((x), (hi), (lo))
AP__FN ap_word ap_pack_64_32(ap_word a, ap_word b) { return __builtin_apara_pack_64_32(a, b); }
AP__FN ap_word ap_pack_64_16(ap_u256 q) { return __builtin_apara_pack_64_16(q); }
AP__FN ap_u128 ap_pack_128_32(ap_u256 q) { return __builtin_apara_pack_128_32(q); }
/* 2026-12-06 (owner: "we move as the engine behaves"; the assembler refuses $pack with more than 2 input registers):
 * the last three $pack forms of the ISA. Lane i of a $pack result = low W bits of source register i (first in the high
 * bits). pack_64_8 (8 inputs, refused) = two legal halves; pack_128_64 / pack_256_64 are identities (no instruction). */
AP__FN ap_word ap_pack_64_8(ap_u256 a, ap_u256 b) {
  ap_word h = (ap_word)((((unsigned long long)a[0] & 0xff) << 24) | (((unsigned long long)a[1] & 0xff) << 16) |
                        (((unsigned long long)a[2] & 0xff) << 8) | ((unsigned long long)a[3] & 0xff));
  ap_word l = (ap_word)((((unsigned long long)b[0] & 0xff) << 24) | (((unsigned long long)b[1] & 0xff) << 16) |
                        (((unsigned long long)b[2] & 0xff) << 8) | ((unsigned long long)b[3] & 0xff));
  return __builtin_apara_pack_64_32(h, l);
}
AP__FN ap_u128 ap_pack_128_64(ap_u128 q) { return q; }
AP__FN ap_u256 ap_pack_256_64(ap_u256 q) { return q; }
/* $cmov: ap_cmov_<cond>_<type>(test, x, old) = (test cond 0) ? x : old */
#define AP_CMOV(c) AP_R3(cmov_##c, i8) AP_R3(cmov_##c, i16) AP_R3(cmov_##c, i32) AP_R3(cmov_##c, i64) \
  AP_R3(cmov_##c, u8) AP_R3(cmov_##c, u16) AP_R3(cmov_##c, u32) AP_R3(cmov_##c, i4) AP_R3(cmov_##c, u4) \
  AP_R3(cmov_##c, f4) AP_R3(cmov_##c, f8) AP_R3(cmov_##c, f16) AP_R3(cmov_##c, f32) AP_R3(cmov_##c, f64)
AP_CMOV(eq) AP_CMOV(gt) AP_CMOV(lt) AP_CMOV(ge) AP_CMOV(le) AP_CMOV(ne)
#undef AP_INT
#undef AP_FLT
#undef AP_VEC
#undef AP_VEC3
#undef AP_IVEC
#undef AP_R1
#undef AP_R2
#undef AP_R3
#undef AP_CD
#undef AP_CS
#undef AP_VS
#undef AP_VW
#undef AP_VC
#undef AP_MEM
#undef AP_CMOV
#undef AP__FN
#endif
