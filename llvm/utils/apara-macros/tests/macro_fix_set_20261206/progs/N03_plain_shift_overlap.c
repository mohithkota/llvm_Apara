#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;
uint16_t A[132]; int64_t g_x;
int main(void) { for (int i = 0; i < 132; i++) A[i] = (uint16_t)(i * 977u + 3); for (int i = 0; i < 128; i++) A[i] = A[i + 4]; U s = 0; for (int i = 0; i < 132; i++) s = s * 131 + A[i]; g_x = (int64_t)s; return 0; }
