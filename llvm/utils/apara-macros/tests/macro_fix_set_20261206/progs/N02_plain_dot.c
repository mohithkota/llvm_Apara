#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;
int8_t A[64], B[64]; int32_t g_x;
int main(void) { for (int i = 0; i < 64; i++) { A[i] = (int8_t)(i * 7 - 100); B[i] = (int8_t)(50 - i); } int32_t s = 0; for (int i = 0; i < 64; i++) s += A[i] * B[i]; g_x = s; return 0; }
