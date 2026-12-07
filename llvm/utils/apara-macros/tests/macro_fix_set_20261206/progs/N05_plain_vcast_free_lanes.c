#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;
int64_t g_in[4], g_out[4];
int main(void) { for (int i = 0; i < 4; i++) g_in[i] = (int64_t)(0x0001000200030004ULL * (U)(i + 1)); for (int i = 0; i < 4; i++) g_out[i] = ap_vadd_vi16((ap_word)g_in[i], (ap_word)g_in[(i + 1) & 3]); return 0; }
