#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;
int16_t A[112]; int16_t B[112]; int32_t W[224]; int64_t g_x, g_y;
int main(void) {
  for (int i = 0; i < 112; i++) { A[i] = (int16_t)((i * 3220 + 61) % 65536 - 32768); B[i] = (int16_t)(i * 11); }
  for (int i = 0; i < 224; i++) W[i] = 0;
  for (int r = 0; r < 3; r++) {
    for (int k = 0; k < 24; k++) {
      ap_word a = ap_ld_be64(&A[4*k + 8]); ap_word b = ap_ld_be64(&B[4*k]);
      A[4*k + 0] = (int16_t)(k * 48);
      ap_st_u64(&B[4*k], ap_vadd_vi16(a, b));
      ap_st_u8(&W[1], (ap_word)(k + r));
      ap_st_u64(&A[4*k + 8], ap_vsub_vi16(ap_ld_be64(&A[4*k + 8]), ap_ld_be64(&B[4*k])));
    }
  }
  U s = 0; for (int i = 0; i < 112; i++) s = s * 31 + (uint16_t)A[i] * 3 + (uint16_t)B[i];
  U t = 0; for (int i = 0; i < 224; i++) t = t * 131 + (uint32_t)W[i];
  g_x = (int64_t)s; g_y = (int64_t)t; return 0;
}
