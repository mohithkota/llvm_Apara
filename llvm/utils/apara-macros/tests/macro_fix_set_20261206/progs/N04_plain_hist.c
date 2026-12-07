#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;
uint8_t A[200]; int32_t H[16]; int64_t g_x;
int main(void) { for (int i = 0; i < 200; i++) A[i] = (uint8_t)(i * 37 + 11); for (int i = 0; i < 200; i++) H[A[i] & 15]++; U s = 0; for (int i = 0; i < 16; i++) s = s * 31 + (uint32_t)H[i]; g_x = (int64_t)s; return 0; }
