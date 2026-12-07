/* P1b-2 value test: cttz i32 / i64 (all bit positions, plus zero for the defined form) and lane sums that LLVM turns
   into llvm.vector.reduce.add of 8 x i8 / 4 x i16 / 2 x i32 (needs -apara-vreduce to become $vreduce +). gcc oracle. */
#include <stdint.h>
uint32_t g_w32[34]; uint64_t g_w64[66];
int32_t g_tz32[34]; int32_t g_tz64[66];
int8_t g_b[64]; int16_t g_h[32]; int32_t g_i[16];
int8_t g_sb[8]; int16_t g_sh[8]; int32_t g_si[8];
static int tz32(uint32_t x) { int n = 0; if (!x) return 32; while (!(x & 1u)) { x >>= 1; n++; } return n; }
int main(void) {
  for (int i = 0; i < 32; i++) g_w32[i] = (0xA5A5A5A5u | 1u) << i;
  g_w32[32] = 0x80000000u; g_w32[33] = 0;
  for (int i = 0; i < 64; i++) g_w64[i] = (0x5A5A5A5A5A5A5A5Bull) << i;
  g_w64[64] = 0x8000000000000000ull; g_w64[65] = 0;
  for (int i = 0; i < 33; i++) g_tz32[i] = __builtin_ctz(g_w32[i]);
  g_tz32[33] = tz32(g_w32[33]);
  for (int i = 0; i < 65; i++) g_tz64[i] = __builtin_ctzll(g_w64[i]);
  g_tz64[65] = 64;
  for (int i = 0; i < 64; i++) g_b[i] = (int8_t)(i * 37 - 100);
  for (int i = 0; i < 32; i++) g_h[i] = (int16_t)(i * 3001 - 30000);
  for (int i = 0; i < 16; i++) g_i[i] = (int32_t)((uint32_t)i * 268435399u - 2000000000u);   /* unsigned: no overflow UB */
  for (int k = 0; k < 8; k++) {            /* 8-lane sums: wrapping i8 / i16 / i32 results */
    int8_t s8 = 0; for (int j = 0; j < 8; j++) s8 += g_b[k * 8 + j]; g_sb[k] = s8;
    int16_t s16 = 0; for (int j = 0; j < 4; j++) s16 += g_h[k * 4 + j]; g_sh[k] = s16;
    uint32_t s32 = 0; for (int j = 0; j < 2; j++) s32 += (uint32_t)g_i[k * 2 + j]; g_si[k] = (int32_t)s32;
  }
  return 0;
}
