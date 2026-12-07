/* Batch-norm style per-channel scale and shift on uint8 NHWC activations: per-channel mean
   is measured, shift = bias - mean*scale, y = clamp((x*scale + shift)/64, 0, 255).
   Number of pixels and channels from globals. */
#include <stdint.h>

#define MAXN 48
#define MAXC 8

int g_n;
int g_c;
uint8_t X[MAXN][MAXC];
int16_t Scale[MAXC];
int16_t Bias[MAXC];
int32_t Shift[MAXC];
uint8_t Y[MAXN][MAXC];
uint8_t YR[MAXN][MAXC];
int32_t g_checksum;

static void batchnorm(void)
{
    int32_t sum[MAXC];
    for (int c = 0; c < g_c; c++) sum[c] = 0;
    for (int n = 0; n < g_n; n++)
        for (int c = 0; c < g_c; c++)
            sum[c] += X[n][c];
    for (int c = 0; c < g_c; c++) {
        int32_t mean = sum[c] / g_n;
        Shift[c] = (int32_t)Bias[c] * 64 - mean * Scale[c];
    }
    for (int n = 0; n < g_n; n++)
        for (int c = 0; c < g_c; c++) {
            int32_t y = ((int32_t)X[n][c] * Scale[c] + Shift[c]) / 64;
            if (y < 0) y = 0;
            if (y > 255) y = 255;
            Y[n][c] = (uint8_t)y;
        }
}

static void reference(void)
{
    for (int c = 0; c < g_c; c++) {
        int32_t s = 0;
        int n = g_n;
        while (n > 0) { n--; s += X[n][c]; }
        int32_t sh = Bias[c] * 64 - (s / g_n) * Scale[c];
        for (n = 0; n < g_n; n++) {
            int32_t t = X[n][c] * Scale[c] + sh;
            int32_t y = t / 64;
            YR[n][c] = (uint8_t)(y > 255 ? 255 : (y < 0 ? 0 : y));
        }
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 37;
    g_c = 6;
    for (int n = 0; n < MAXN; n++)
        for (int c = 0; c < MAXC; c++)
            X[n][c] = (uint8_t)((n * 73 + c * 29 + 17) % 256);
    for (int c = 0; c < MAXC; c++) {
        Scale[c] = (int16_t)(40 + c * 23);
        Bias[c] = (int16_t)(128 - c * 9);
    }
    batchnorm();
    reference();
    uint32_t cs = 0;
    for (int n = 0; n < g_n; n++)
        for (int c = 0; c < g_c; c++) {
            if (Y[n][c] != YR[n][c]) return 1;
            cs = cs * 31u + Y[n][c];
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
