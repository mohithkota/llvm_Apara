#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

uint16_t A[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (uint16_t)(i * 5);
  U s = 0; for (int k = 0; k < 16; k++) { ap_st_u64(&A[4*k], (ap_word)(0x0102030405060708ULL * (U)(k + 1))); s = s * 5 + A[4*k + 1] + A[4*k + 3]; }
  g_x = (int64_t)s; return 0; }
