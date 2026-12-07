/* generated single-file version of val_mem.c (ap_lists.h + val_common.h inlined) */
#include <apara_c.h>
/* ap_lists.h -- the APARA-C name lists for the tests (same families as apara_c.h / BuiltinsAPARA.def). */
#define T_INT(M, op) M(op, i8) M(op, i16) M(op, i32) M(op, i64) M(op, u8) M(op, u16) M(op, u32) M(op, u64) M(op, i4) M(op, u4)
#define T_FLT(M, op) M(op, f4) M(op, f8) M(op, f16) M(op, f32) M(op, f64)
#define T_VEC(M, op) M(op, vi4) M(op, vi8) M(op, vi16) M(op, vi32) M(op, vu4) M(op, vu8) M(op, vu16) M(op, vu32) \
                     M(op, vf4) M(op, vf8) M(op, vf16) M(op, vf32)
#define T_VEC3(M, op) M(op, vi8) M(op, vi16) M(op, vi32) M(op, vu8) M(op, vu16) M(op, vu32) M(op, vf4) M(op, vf8) M(op, vf16) M(op, vf32)
#define T_IVEC(M, op) M(op, vi4) M(op, vi8) M(op, vi16) M(op, vi32) M(op, vu4) M(op, vu8) M(op, vu16) M(op, vu32)
#define T_ALU(M) T_INT(M, add) T_INT(M, sub) T_INT(M, mul) T_INT(M, or) T_INT(M, and) T_INT(M, xor) \
                 T_INT(M, nor) T_INT(M, nand) T_INT(M, xnor)
#define T_CS(M, s) M(s, i8) M(s, i16) M(s, i32) M(s, i64) M(s, u8) M(s, u16) M(s, u32) M(s, u64) M(s, f4) M(s, f8) M(s, f16) M(s, f32) M(s, f64)
#define T_CAST(M) T_CS(M, i8) T_CS(M, i16) T_CS(M, i32) T_CS(M, i64) T_CS(M, u8) T_CS(M, u16) T_CS(M, u32) T_CS(M, u64) \
                  T_CS(M, i4) T_CS(M, u4) T_CS(M, f4) T_CS(M, f8) T_CS(M, f16) T_CS(M, f32) T_CS(M, f64)
#define T_VS(M, fd, fs) M(fd##4, fs##4) M(fd##8, fs##8) M(fd##16, fs##16) M(fd##32, fs##32)
#define T_VWD(M, fd, fs) M(fd##8, fs##4) M(fd##16, fs##8) M(fd##32, fs##16)
#define T_VNR(M, fd, fs) M(fd##4, fs##8) M(fd##8, fs##16) M(fd##16, fs##32)
#define T_VFAM(X, M) X(M, vi, vi) X(M, vi, vu) X(M, vi, vf) X(M, vu, vi) X(M, vu, vu) X(M, vu, vf) X(M, vf, vi) X(M, vf, vu) X(M, vf, vf)
#define T_MEMT(M) M(i8) M(i16) M(i32) M(i64) M(u8) M(u16) M(u32) M(u64) M(f8) M(f16) M(f32) M(f64)
#define T_CMOVT(M, c) M(c, i8) M(c, i16) M(c, i32) M(c, i64) M(c, u8) M(c, u16) M(c, u32) M(c, i4) M(c, u4) \
                      M(c, f4) M(c, f8) M(c, f16) M(c, f32) M(c, f64)
#define T_CMOV(M) T_CMOVT(M, eq) T_CMOVT(M, gt) T_CMOVT(M, lt) T_CMOVT(M, ge) T_CMOVT(M, le) T_CMOVT(M, ne)
/* val_common.h -- shared inputs for the APARA-C VALUE tests: our compiler (apara_c.h -> one instruction each) vs gcc
 * (compiler/include/apara_c.h = documented meaning). Every result array is an output global: the t1 oracle compares
 * all of them; a mismatch names the array = the macro. Inputs set at run time (no constant folding). */
#define N 8
ap_word A[N], B[N], BD[N], BS[N];          /* raw 64-bit operands; BD: nonzero divisors; BS: shift counts 0..7 */
ap_word F4[N], F8[N], F16[N], F32[N], F64[N], G4[N], G8[N], G16[N], G32[N], G64[N];   /* float bit patterns */
static void val_inputs(void) {
  static const unsigned long long a[N] = {0x0ULL, 0x1ULL, 0xffffffffffffffffULL, 0x7fULL, 0x80ULL, 0x0123456789abcdefULL,
                                          0xfedcba9876543210ULL, 0x8000000000000001ULL};
  static const unsigned long long b[N] = {0x5ULL, 0xfffffffffffffff3ULL, 0x3ULL, 0x7fffULL, 0xff80ULL, 0x00000000ffff0001ULL,
                                          0x13579bdf2468ace0ULL, 0x2ULL};
  static const long long bd[N] = {3, -7, 5, 1, 2, -3, 11, 13};
  static const long long bs[N] = {0, 1, 2, 3, 5, 6, 7, 4};
  static const unsigned long long f4[N] = {0x2, 0x4, 0x3, 0xa, 0x5, 0x1, 0x6, 0x7};            /* 1, 2, 1.5, -1, 3, .5, 4, 6 */
  static const unsigned long long g4[N] = {0x2, 0x1, 0x4, 0x2, 0x9, 0x3, 0x1, 0xc};
  static const unsigned long long f8[N] = {0x38, 0x40, 0x3c, 0xb8, 0x44, 0x30, 0x01, 0x77};
  static const unsigned long long g8[N] = {0x30, 0x38, 0x40, 0x44, 0xb0, 0x3c, 0x01, 0x38};
  static const unsigned long long f16[N] = {0x3c00, 0x4000, 0x3e00, 0xbc00, 0x4200, 0x3800, 0x0001, 0x7bff};
  static const unsigned long long g16[N] = {0x3800, 0x3c00, 0x4000, 0x4200, 0xb800, 0x3e00, 0x0001, 0x3c00};
  static const unsigned long long f32[N] = {0x3f800000, 0x40000000, 0x3fc00000, 0xbf800000, 0x40400000, 0x3f000000, 0x3eaaaaab, 0x7f7fffff};
  static const unsigned long long g32[N] = {0x3f000000, 0x3f800000, 0x40000000, 0x40400000, 0xbf000000, 0x3fc00000, 0x40490fdb, 0x3f800000};
  static const unsigned long long f64[N] = {0x3ff0000000000000ULL, 0x4000000000000000ULL, 0x3ff8000000000000ULL, 0xbff0000000000000ULL,
                                            0x4008000000000000ULL, 0x3fe0000000000000ULL, 0x3fd5555555555555ULL, 0x400921fb54442d18ULL};
  static const unsigned long long g64[N] = {0x3fe0000000000000ULL, 0x3ff0000000000000ULL, 0x4000000000000000ULL, 0x4008000000000000ULL,
                                            0xbfe0000000000000ULL, 0x3ff8000000000000ULL, 0x4005bf0a8b145769ULL, 0x3ff0000000000000ULL};
  for (int i = 0; i < N; i++) {
    A[i] = (ap_word)a[i]; B[i] = (ap_word)b[i]; BD[i] = bd[i]; BS[i] = bs[i];
    F4[i] = (ap_word)f4[i]; F8[i] = (ap_word)f8[i]; F16[i] = (ap_word)f16[i]; F32[i] = (ap_word)f32[i]; F64[i] = (ap_word)f64[i];
    G4[i] = (ap_word)g4[i]; G8[i] = (ap_word)g8[i]; G16[i] = (ap_word)g16[i]; G32[i] = (ap_word)g32[i]; G64[i] = (ap_word)g64[i];
  }
}
/* val_mem.c -- VALUE test: $ld / $st of every width and type tag, post-increment loads, big-endian words from bytes,
 * u128 / u256 pair / quad moves. */
signed char mi8[16]; short mi16[16]; int mi32[16]; long long mi64[16];
unsigned char mu8[16] __attribute__((aligned(8))); unsigned short mu16[16]; unsigned int mu32[16]; unsigned long long mu64[16];
long long w128[4] __attribute__((aligned(16))), o128[4] __attribute__((aligned(16)));
long long w256[8] __attribute__((aligned(32))), o256[8] __attribute__((aligned(32)));
signed char si8[8]; short si16[8]; int si32[8]; long long si64[8]; unsigned char su8[8]; unsigned short su16[8];
unsigned int su32[8]; unsigned long long su64[8];
#define LD(t, arr) ap_word r_ld_##t[N]; ap_word r_ldpi_##t[N];
LD(i8, mi8) LD(i16, mi16) LD(i32, mi32) LD(i64, mi64) LD(u8, mu8) LD(u16, mu16) LD(u32, mu32) LD(u64, mu64)
LD(f8, mu8) LD(f16, mu16) LD(f32, mu32) LD(f64, mu64)
ap_word r_ld_be64[2], r_ld_be32[4], r_u128[4], r_u256[8];
#define RL(t, arr) for (int i = 0; i < N; i++) r_ld_##t[i] = ap_ld_##t(&arr[i]); \
  { long long ix = 0; for (int i = 0; i < N; i++) r_ldpi_##t[i] = ap_ldpi_##t(arr, &ix, 1); }
#define RS(t, arr, dst) for (int i = 0; i < N; i++) ap_st_##t(&dst[i], A[i]);
int main(void) {
  val_inputs();
  for (int i = 0; i < 16; i++) { unsigned long long v = (unsigned long long)A[i % N] ^ ((unsigned long long)B[i % N] << (i % 7));
    mi8[i] = (signed char)v; mi16[i] = (short)v; mi32[i] = (int)v; mi64[i] = (long long)v;
    mu8[i] = (unsigned char)v; mu16[i] = (unsigned short)v; mu32[i] = (unsigned int)v; mu64[i] = v; }
  for (int i = 0; i < 4; i++) w128[i] = A[i] ^ B[i];
  for (int i = 0; i < 8; i++) w256[i] = A[i] + B[i];
  RL(i8, mi8) RL(i16, mi16) RL(i32, mi32) RL(i64, mi64) RL(u8, mu8) RL(u16, mu16) RL(u32, mu32) RL(u64, mu64)
  RL(f8, mu8) RL(f16, mu16) RL(f32, mu32) RL(f64, mu64)
  RS(i8, mi8, si8) RS(i16, mi16, si16) RS(i32, mi32, si32) RS(i64, mi64, si64)
  RS(u8, mu8, su8) RS(u16, mu16, su16) RS(u32, mu32, su32) RS(u64, mu64, su64)
  r_ld_be64[0] = ap_ld_be64(&mu8[0]); r_ld_be64[1] = ap_ld_be64(&mu8[8]);
  for (int i = 0; i < 4; i++) r_ld_be32[i] = ap_ld_be32(&mu8[4 * i]);
  { ap_u128 p = ap_ld_u128(w128); ap_st_u128(o128, p); ap_u128 q = ap_ld_u128(&w128[2]); r_u128[0] = p[0]; r_u128[1] = p[1]; r_u128[2] = q[0]; r_u128[3] = q[1]; }
  { ap_u256 p = ap_ld_u256(w256); ap_st_u256(o256, p); ap_u256 q = ap_ld_u256(&w256[4]); for (int k = 0; k < 4; k++) { r_u256[k] = p[k]; r_u256[4 + k] = q[k]; } }
  return 0;
}
