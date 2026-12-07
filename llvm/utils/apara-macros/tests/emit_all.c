/* emit_all.c -- EMITS check: one noinline function per APARA-C name; compile with clang --target=apara -O2 -S and
 * check that function f_<name> holds exactly its instruction (checker: check_emit.py). Not run, so no main logic. */
#include <apara_c.h>
#include "ap_lists.h"
#define NI __attribute__((noinline))
#define E1(op, t) NI ap_word f_##op##_##t(ap_word a) { return ap_##op##_##t(a); }
#define E2(op, t) NI ap_word f_##op##_##t(ap_word a, ap_word b) { return ap_##op##_##t(a, b); }
#define E3(op, t) NI ap_word f_##op##_##t(ap_word a, ap_word b, ap_word c) { return ap_##op##_##t(a, b, c); }
T_ALU(E2) T_INT(E2, div) T_INT(E2, shl) T_INT(E2, shr)
T_FLT(E2, add) T_FLT(E2, sub) T_FLT(E2, mul) E2(div, f32) E2(div, f64) E1(fsqrt, f32) E1(fsqrt, f64)
#define EI(op, t) NI ap_word f_##op##_##t(ap_word a) { return ap_##op##_##t(a, -7); }
T_INT(EI, addi)
T_VEC3(E2, vadd) T_VEC3(E2, vsub) T_VEC3(E2, vmul) T_VEC3(E2, vadd_rep) T_VEC3(E2, vsub_rep) T_VEC3(E2, vmul_rep)
T_VEC(E1, vreduce_add) T_VEC(E1, vreduce_max) T_VEC(E1, vreduce_min) E1(vreduce_mul, vi32) E1(vreduce_mul, vu32) E1(vreduce_mul, vf32)
T_VEC(E2, dot) T_IVEC(E3, dot_acc)
T_VEC(E1, abs) E1(abs, u4) E1(abs, u8) E1(abs, u16) E1(abs, u32) T_FLT(E1, abs)
#define EC(s, d) NI ap_word f_cast_##d##_from_##s(ap_word a) { return ap_cast_##d##_from_##s(a); }
T_CAST(EC)
#define EVS(d, s) NI ap_word f_vcast_##d##_from_##s(ap_word a) { return ap_vcast_##d##_from_##s(a); }
#ifndef SKIP_PAIR
#define EVW(d, s) NI ap_u128 f_vcast_##d##_from_##s(ap_word a) { return ap_vcast_##d##_from_##s(a); }
#else
#define EVW(d, s)
#endif
#define EVN(d, s) NI ap_word f_vcast_##d##_from_##s(ap_word a, ap_word b) { return ap_vcast_##d##_from_##s(a, b); }
T_VFAM(T_VS, EVS) T_VFAM(T_VWD, EVW) T_VFAM(T_VNR, EVN)
#define EM(t) NI ap_word f_ld_##t(const void *p) { return ap_ld_##t(p); } \
              NI void f_st_##t(void *p, ap_word v) { ap_st_##t(p, v); } \
              NI ap_word f_ldpi_##t(const void *p, long long *ix) { return ap_ldpi_##t(p, ix, 2); }
T_MEMT(EM)
NI ap_word f_ld_be64(const void *p) { return ap_ld_be64(p); }
NI ap_word f_ld_be32(const void *p) { return ap_ld_be32(p); }
NI ap_word f_pack_64_8(ap_u256 a, ap_u256 b) { return ap_pack_64_8(a, b); }
#ifndef SKIP_PAIR
NI ap_u128 f_ld_u128(const void *p) { return ap_ld_u128(p); }
#endif
#ifndef SKIP_PAIR
NI void f_st_u128(void *p, ap_u128 v) { ap_st_u128(p, v); }
#endif
NI ap_u256 f_ld_u256(const void *p) { return ap_ld_u256(p); }
NI void f_st_u256(void *p, const ap_u256 *v) { ap_st_u256(p, *v); }   /* u256 by pointer: no 256-bit call argument */
NI ap_word f_set(void) { return ap_set(3, 0x1234); }
NI ap_word f_slice(ap_word x) { return ap_slice(x, 47, 8); }
NI ap_word f_pack_64_32(ap_word a, ap_word b) { return ap_pack_64_32(a, b); }
NI ap_word f_pack_64_16(const ap_u256 *q) { return ap_pack_64_16(*q); }
#ifndef SKIP_PAIR
NI ap_u128 f_pack_128_32(ap_u256 q) { return ap_pack_128_32(q); }
#endif
#define ECM(c, t) E3(cmov_##c, t)
T_CMOV(ECM)
int main(void) { return 0; }
