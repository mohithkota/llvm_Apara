#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;
struct P { int16_t x, y; int32_t w; }; struct P Q[32]; int64_t g_x;
int main(void) { for (int i = 0; i < 32; i++) { Q[i].x = (int16_t)i; Q[i].y = (int16_t)(-i); Q[i].w = i * i; } U s = 0; for (int i = 0; i < 32; i++) s = s * 31 + (uint32_t)(Q[i].x * Q[i].y + Q[i].w); g_x = (int64_t)s; return 0; }
