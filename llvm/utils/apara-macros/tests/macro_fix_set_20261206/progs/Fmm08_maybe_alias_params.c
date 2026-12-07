#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

uint16_t A[128]; int64_t g_x, g_y;
U mv(uint16_t *d, const uint16_t *s, int n) { U t = 0;
  for (int k = 0; k < n; k++) { ap_st_u64(d + 4*k, ap_ld_be64(s + 4*k)); t += (U)ap_ld_be64(d + 4*k); } return t; }
int main(void) { for (int i = 0; i < 128; i++) A[i] = (uint16_t)(i * 321u);
  g_x = (int64_t)mv(A, A + 4, 16); g_y = (int64_t)mv(A + 64, A + 60, 8);
  U s = 0; for (int i = 0; i < 128; i++) s = s * 31 + A[i]; g_x ^= (int64_t)s; return 0; }
