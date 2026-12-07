#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

uint32_t A[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (uint32_t)(i * 7919u);
  for (int r = 0; r < 3; r++) for (int k = 0; k < 32; k++) ap_st_u64(&A[2*k], (ap_word)((U)ap_ld_be64(&A[2*k]) * 3 + (U)ap_ld_be64(&A[(2*k + 2) & 63])));
  U s = 0; for (int i = 0; i < 64; i++) s = s * 31 + A[i]; g_x = (int64_t)s; return 0; }
