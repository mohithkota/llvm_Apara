#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

uint16_t A[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (uint16_t)i;
  U s = 0; for (int k = 0; k < 16; k++) { ap_st_u16(&A[4*k + (k & 3)], (ap_word)(0xBEEF + k)); s = s * 7 + (U)ap_ld_be64(&A[4*k]); }
  g_x = (int64_t)s; return 0; }
