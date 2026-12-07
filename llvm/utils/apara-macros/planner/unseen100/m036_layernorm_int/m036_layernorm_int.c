/* Integer layer normalisation over each row of int8 activations: mean, variance,
   integer square root, then y = (x-mean)*gamma/(sd+1) + beta saturated to int16. */
#include <stdint.h>

#define ROWS 10
#define COLS 24

int8_t X[ROWS][COLS];
int16_t Gamma[COLS], Beta[COLS];
int16_t Y[ROWS][COLS];
int16_t YR[ROWS][COLS];
int32_t g_checksum;

static uint32_t isqrt_bits(uint32_t v)
{
    uint32_t res = 0, bit = 1u << 30;
    while (bit > v) bit >>= 2;
    while (bit != 0) {
        if (v >= res + bit) {
            v -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

static int16_t sat16(int32_t v)
{
    if (v > 32767) return 32767;
    if (v < -32768) return -32768;
    return (int16_t)v;
}

static void layernorm(void)
{
    for (int r = 0; r < ROWS; r++) {
        int32_t s = 0;
        for (int c = 0; c < COLS; c++) s += X[r][c];
        int32_t mean = s / COLS;
        int32_t v = 0;
        for (int c = 0; c < COLS; c++) {
            int32_t d = X[r][c] - mean;
            v += d * d;
        }
        int32_t sd = (int32_t)isqrt_bits((uint32_t)(v / COLS));
        for (int c = 0; c < COLS; c++)
            Y[r][c] = sat16((X[r][c] - mean) * Gamma[c] * 4 / (sd + 1) + Beta[c]);
    }
}

static void reference(void)
{
    int r = ROWS;
    while (r-- > 0) {
        int32_t s = 0;
        for (int c = COLS - 1; c >= 0; c--) s += X[r][c];
        int32_t mean = s / COLS;
        int32_t v = 0;
        for (int c = COLS - 1; c >= 0; c--)
            v += (X[r][c] - mean) * (X[r][c] - mean);
        v /= COLS;
        int32_t sd = 0;
        while ((sd + 1) * (sd + 1) <= v) sd++;
        for (int c = 0; c < COLS; c++) {
            int32_t num = (X[r][c] - mean) * Gamma[c] * 4;
            int32_t y = num / (sd + 1) + Beta[c];
            YR[r][c] = (int16_t)(y < -32768 ? -32768 : (y > 32767 ? 32767 : y));
        }
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            X[r][c] = (int8_t)((r * 59 + c * 37 + 11) % 255 - 127) / (1 + r % 4);
    for (int c = 0; c < COLS; c++) {
        Gamma[c] = (int16_t)(200 + (c * 83) % 900);
        Beta[c] = (int16_t)((c * 211) % 4001 - 2000);
    }
    layernorm();
    reference();
    uint32_t cs = 0;
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++) {
            if (Y[r][c] != YR[r][c]) return 1;
            cs = cs * 31u + (uint32_t)(uint16_t)Y[r][c];
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
