#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

uint16_t A[132]; int64_t g_x;
int main(void) { for (int i = 0; i < 132; i++) A[i] = (uint16_t)(i * 977u + 3);
  for (int k = 31; k >= 0; k--) ap_st_u64(&A[4*k + 4], ap_ld_be64(&A[4*k]));    /* move right by one word, in order */
  U s = 0; for (int i = 0; i < 132; i++) s = s * 131 + A[i]; g_x = (int64_t)s; return 0; }
