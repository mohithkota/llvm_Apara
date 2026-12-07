#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

int32_t A[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = i * 7919;
  long long ix = 0; U s = 0; for (int k = 0; k < 32; k++) s = s * 13 + (U)ap_ldpi_i32(A, &ix, 2); g_x = (int64_t)s; return 0; }
