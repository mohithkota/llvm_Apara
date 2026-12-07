#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

uint16_t A[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (uint16_t)(i * 5);
  U s = 0; for (int k = 0; k < 16; k++) { A[4*k + 2] = (uint16_t)(k * 1000 + 7); s = s * 5 + (U)ap_ld_be64(&A[4*k]); }
  g_x = (int64_t)s; return 0; }
