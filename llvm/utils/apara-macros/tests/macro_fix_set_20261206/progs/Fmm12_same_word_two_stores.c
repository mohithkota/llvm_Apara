#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

uint64_t A[16]; int64_t g_x;
int main(void) { for (int i = 0; i < 16; i++) A[i] = (uint64_t)i;
  U s = 0; for (int k = 0; k < 16; k++) { ap_st_u64(&A[k], (ap_word)(k * 3)); ap_st_u32(&A[k], (ap_word)(0xCAFE0000u + k)); s = s * 11 + (U)ap_ld_be64(&A[k]); }
  g_x = (int64_t)s; return 0; }
