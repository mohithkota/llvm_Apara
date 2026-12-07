#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

uint8_t A[128]; int64_t g_x;
int main(void) { for (int i = 0; i < 128; i++) A[i] = (uint8_t)(i * 13);
  U s = 0; for (int k = 0; k < 16; k++) { ap_st_u8(&A[8*k + (k & 7)], (ap_word)(0xA5 ^ k)); s = s * 3 + (U)ap_ld_be64(&A[8*k]); s += A[8*k + 7]; }
  g_x = (int64_t)s; return 0; }
