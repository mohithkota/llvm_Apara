#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

uint16_t A[128], B[128]; int64_t g_x;
int main(void) { for (int i = 0; i < 128; i++) { A[i] = (uint16_t)i; B[i] = (uint16_t)(1000 - i); }
  for (int k = 0; k < 32; k++) { ap_word a = ap_ld_be64(&A[4*k]), b = ap_ld_be64(&B[4*k]); ap_st_u64(&A[4*k], b); ap_st_u64(&B[4*k], a); }
  U s = 0; for (int i = 0; i < 128; i++) s = s * 31 + A[i] * 3 + B[i]; g_x = (int64_t)s; return 0; }
