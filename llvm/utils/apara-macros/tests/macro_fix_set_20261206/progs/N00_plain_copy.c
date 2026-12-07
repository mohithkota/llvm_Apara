#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;
uint16_t S[256], Dd[256]; int64_t g_x;
int main(void) { for (int i = 0; i < 256; i++) S[i] = (uint16_t)(i * 40503u); for (int i = 0; i < 256; i++) Dd[i] = S[i]; U s = 0; for (int i = 0; i < 256; i++) s = s * 31 + Dd[i]; g_x = (int64_t)s; return 0; }
