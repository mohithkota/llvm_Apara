#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

int16_t A[64]; int32_t Out[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (int16_t)((i * 1237) % 4001 - 2000);
  for (int w = 0; w < 16; w++) { ap_u128 r = ap_vcast_vi32_from_vi16(ap_ld_be64(&A[4*w])); ap_st_u64(&Out[4*w], r[0]); ap_st_u64(&Out[4*w + 2], r[1]); }
  U s = 0; for (int i = 0; i < 64; i++) s = s * 31 + (uint32_t)Out[i]; g_x = (int64_t)s; return 0; }
