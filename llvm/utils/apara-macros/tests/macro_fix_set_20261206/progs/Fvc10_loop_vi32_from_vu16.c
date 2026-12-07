#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

int16_t A[64]; int64_t acc0, acc1; int64_t g_out[2];
int main(void) {
    for (int i = 0; i < 64; i++) A[i] = (int16_t)((i * 2731 + 17) % 65536 - 32768);
    ap_word s0 = 0, s1 = 0;
    for (int w = 0; w < 16; w++) {
        ap_u128 r = ap_vcast_vi32_from_vu16(ap_ld_be64(&A[4 * w]));
        s0 = ap_vadd_vi32(s0, r[0]); s1 = ap_vsub_vi32(s1, r[1]);
    }
    g_out[0] = s0; g_out[1] = s1;
    return 0;
}
