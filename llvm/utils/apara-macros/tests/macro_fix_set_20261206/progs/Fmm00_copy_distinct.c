#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

uint16_t S[256], Dd[256]; int64_t g_x;
int main(void) { for (int i = 0; i < 256; i++) S[i] = (uint16_t)(i * 40503u);
  for (int k = 0; k < 64; k += 4) { ap_word a = ap_ld_be64(&S[4*k]), b = ap_ld_be64(&S[4*k+4]), c = ap_ld_be64(&S[4*k+8]), d = ap_ld_be64(&S[4*k+12]);
    ap_st_u64(&Dd[4*k], a); ap_st_u64(&Dd[4*k+4], b); ap_st_u64(&Dd[4*k+8], c); ap_st_u64(&Dd[4*k+12], d); }
  U s = 0; for (int i = 0; i < 256; i++) s = s * 31 + Dd[i]; g_x = (int64_t)s; return 0; }
