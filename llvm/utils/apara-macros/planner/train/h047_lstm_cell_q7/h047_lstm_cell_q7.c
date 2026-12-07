/* Fixed-point LSTM layer (hidden 6, input 5, 9 steps, Q7, hard sigmoid/tanh, clamped cell state); writes h per step. */
#include <stdint.h>
#define H 6
#define I 5
#define T 9
int8_t g_x[T][I];
int8_t g_wx[4][H][I];
int8_t g_wh[4][H][H];
int16_t g_b[4][H];
int8_t g_hout[T][H];
int32_t g_cfin[H];
int32_t g_checksum;
static int32_t clampi(int32_t v, int32_t lo, int32_t hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}
int main(void)
{
    /* KERNEL BEGIN */
    int32_t h[H], c[H];
    for (int j = 0; j < H; j++) { h[j] = 0; c[j] = 0; }
    for (int t = 0; t < T; t++) {
        int32_t pre[4][H];
        for (int g = 0; g < 4; g++)
            for (int j = 0; j < H; j++) {
                int32_t a = g_b[g][j];
                for (int i = 0; i < I; i++) a += g_wx[g][j][i] * (int32_t)g_x[t][i];
                for (int k = 0; k < H; k++) a += g_wh[g][j][k] * h[k];
                pre[g][j] = a;
            }
        for (int j = 0; j < H; j++) {
            int32_t gi = clampi((pre[0][j] >> 9) + 64, 0, 128);
            int32_t gf = clampi((pre[1][j] >> 9) + 64, 0, 128);
            int32_t go = clampi((pre[2][j] >> 9) + 64, 0, 128);
            int32_t gg = clampi(pre[3][j] >> 7, -127, 127);
            c[j] = clampi((gf * c[j] + gi * gg) >> 7, -1000, 1000);
            h[j] = (go * clampi(c[j], -127, 127)) >> 7;
            g_hout[t][j] = (int8_t)h[j];
        }
    }
    for (int j = 0; j < H; j++) g_cfin[j] = c[j];
    /* KERNEL END */
    uint32_t cs = 0;
    for (int t = 0; t < T; t++)
        for (int j = 0; j < H; j++) cs = cs * 31u + (uint32_t)(int32_t)g_hout[t][j];
    for (int j = 0; j < H; j++) cs = cs * 31u + (uint32_t)g_cfin[j];
    g_checksum = (int32_t)cs;
    int32_t hs[H], cc[H];
    for (int j = 0; j < H; j++) { hs[j] = 0; cc[j] = 0; }
    const int8_t *wx = &g_wx[0][0][0];
    const int8_t *wh = &g_wh[0][0][0];
    int t = 0;
    while (t < T) {
        int32_t nh[H];
        for (int j = 0; j < H; j++) {
            int32_t v[4];
            for (int g = 0; g < 4; g++) {
                int32_t a = g_b[g][j];
                const int8_t *rx = wx + (g * H + j) * I;
                const int8_t *rh = wh + (g * H + j) * H;
                for (int i = I - 1; i >= 0; i--) a += rx[i] * (int32_t)g_x[t][i];
                for (int k = H - 1; k >= 0; k--) a += rh[k] * hs[k];
                v[g] = a;
            }
            int32_t i1 = clampi((v[0] >> 9) + 64, 0, 128), f1 = clampi((v[1] >> 9) + 64, 0, 128);
            int32_t o1 = clampi((v[2] >> 9) + 64, 0, 128), g1 = clampi(v[3] >> 7, -127, 127);
            cc[j] = clampi((f1 * cc[j] + i1 * g1) >> 7, -1000, 1000);
            nh[j] = (o1 * clampi(cc[j], -127, 127)) >> 7;
        }
        for (int j = 0; j < H; j++) {
            hs[j] = nh[j];
            if ((int8_t)hs[j] != g_hout[t][j]) return 1 + ((t * H + j) % 100);
        }
        t++;
    }
    for (int j = 0; j < H; j++)
        if (cc[j] != g_cfin[j]) return 60 + j;
    return 0;
}
