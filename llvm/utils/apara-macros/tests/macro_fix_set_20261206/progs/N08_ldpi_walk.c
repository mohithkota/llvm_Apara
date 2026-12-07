#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

int16_t A[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (int16_t)(i * 99 - 3000);
  long long ix = 0; U s = 0; for (int k = 0; k < 64; k++) s = s * 7 + (U)ap_ldpi_i16(A, &ix, 1); g_x = (int64_t)s; return 0; }
