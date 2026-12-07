#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;
int16_t A[64]; int32_t B[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (int16_t)(i * 1237 - 30000); for (int i = 0; i < 64; i++) B[i] = A[i] * 3; U s = 0; for (int i = 0; i < 64; i++) s = s * 31 + (uint32_t)B[i]; g_x = (int64_t)s; return 0; }
