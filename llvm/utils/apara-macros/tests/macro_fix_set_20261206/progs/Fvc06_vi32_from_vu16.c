#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

int64_t g_in[6]; int64_t g_lo[6], g_hi[6];
int main(void) {
    for (int i = 0; i < 6; i++) g_in[i] = (int64_t)(0x8001FF7F00807FFFULL * (U)(i + 1) ^ (U)(0x0123456789ABCDEFULL >> i));
    for (int i = 0; i < 6; i++) { ap_u128 r = ap_vcast_vi32_from_vu16((ap_word)g_in[i]); g_lo[i] = r[0]; g_hi[i] = r[1]; }
    return 0;
}
