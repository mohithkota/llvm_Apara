/* 3-tap FIR smoothing of a uint8 signal with uint8 coefficients into uint16 output; length from input g_n. */
#include <stdint.h>
#define MAXN 250
uint8_t g_x[MAXN];
uint8_t g_h[3];
int32_t g_n;
uint16_t g_y[MAXN];
int32_t g_checksum;
int main(void)
{
    int n = g_n;
    if (n > MAXN) n = MAXN;
    if (n < 3) n = 3;
    int m = n - 2;
    /* KERNEL BEGIN */
    for (int i = 0; i < m; i++)
        g_y[i] = (uint16_t)((uint32_t)g_h[0] * g_x[i] + (uint32_t)g_h[1] * g_x[i + 1] + (uint32_t)g_h[2] * g_x[i + 2]);
    /* KERNEL END */
    uint32_t cs = 0;
    for (int i = 0; i < m; i++) cs = cs * 31u + g_y[i];
    g_checksum = (int32_t)cs;
    uint32_t d0 = 0, d1 = 0;
    int i = 0, o = 0;
    int bad = 0;
    while (i < n) {
        uint32_t cur = g_x[i];
        if (i >= 2) {
            uint32_t a = g_h[0] * d1 + g_h[1] * d0 + g_h[2] * cur;
            if ((uint16_t)a != g_y[o]) bad = 1 + (o % 100);
            o++;
        }
        d1 = d0;
        d0 = cur;
        i++;
    }
    return bad;
}
