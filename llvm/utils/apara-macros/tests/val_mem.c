/* val_mem.c -- VALUE test: $ld / $st of every width and type tag, post-increment loads, big-endian words from bytes,
 * u128 / u256 pair / quad moves. */
#include "val_common.h"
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
