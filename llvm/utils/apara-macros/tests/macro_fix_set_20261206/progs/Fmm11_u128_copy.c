#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

uint32_t A[64], B[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (uint32_t)(i * 2246822519u);
  for (int k = 0; k < 16; k++) ap_st_u128(&B[4*k], ap_ld_u128(&A[4*k]));
  for (int k = 0; k < 15; k++) ap_st_u128(&A[4*k + 4], ap_ld_u128(&A[4*k]));
  U s = 0; for (int i = 0; i < 64; i++) s = s * 31 + A[i] + B[i]; g_x = (int64_t)s; return 0; }
