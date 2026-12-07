#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

uint32_t A[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (uint32_t)(i * 2654435761u);
  U s = 0; for (int k = 0; k < 32; k++) { ap_st_u64(&A[2*k], (ap_word)(0x1111111100000000ULL * (U)k + (U)k)); s += (U)ap_ld_be64(&A[2*k]); s ^= (U)ap_ld_be64(&A[(2*k + 2) & 63]); }
  g_x = (int64_t)s; return 0; }
