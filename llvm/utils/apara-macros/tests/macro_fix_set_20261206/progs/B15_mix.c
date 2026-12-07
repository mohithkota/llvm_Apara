#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;
int16_t A[88]; int16_t B[88]; int32_t W[176]; int64_t g_x, g_y;
int main(void) {
  for (int i = 0; i < 88; i++) { A[i] = (int16_t)((i * 5101 + 29) % 65536 - 32768); B[i] = (int16_t)(i * 68); }
  for (int i = 0; i < 176; i++) W[i] = 0;
  for (int r = 0; r < 1; r++) {
    for (int k = 17; k >= 0; k--) {
      ap_word a = ap_ld_be64(&A[4*k + 4]); ap_word b = ap_ld_be64(&B[4*k]);
      ap_st_u64(&B[4*k], ap_vadd_vi16(a, b));
      ap_st_u8(&W[3], (ap_word)(k + r));
      ap_u128 c = ap_vcast_vi32_from_vi16(ap_ld_be64(&B[4*k]));
      ap_st_u64(&W[4*k], c[0]); ap_st_u64(&W[4*k + 2], c[1]);
      ap_st_u64(&A[4*k + 4], ap_vsub_vi16(ap_ld_be64(&A[4*k + 4]), ap_ld_be64(&B[4*k])));
    }
  }
  U s = 0; for (int i = 0; i < 88; i++) s = s * 31 + (uint16_t)A[i] * 3 + (uint16_t)B[i];
  U t = 0; for (int i = 0; i < 176; i++) t = t * 131 + (uint32_t)W[i];
  g_x = (int64_t)s; g_y = (int64_t)t; return 0;
}
