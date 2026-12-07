/* Quantized dense layer: int8 inputs and weights, int32 bias, then per-output requantization
   (multiply, rounding shift by 15, add zero point, clamp to int8). Reference uses division instead of shifts. */
#include <stdint.h>

#define IN 40
#define OUT 24
#define SHIFT 15
#define ZP (-3)

int8_t x[IN];
int8_t W[OUT][IN];
int32_t bias[OUT];
int32_t mult[OUT];
int8_t y[OUT];
int32_t acc_ref[OUT];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < IN; i++)
        x[i] = (int8_t)((i * 53 + 7) % 41 - 20);
    for (int o = 0; o < OUT; o++) {
        for (int i = 0; i < IN; i++)
            W[o][i] = (int8_t)((o * 19 + i * 67 + 3) % 61 - 30);
        bias[o] = (o * 313 + 41) % 1001 - 500;
        mult[o] = 700 + (o * 157) % 801;
    }
}

static int8_t requant(int32_t acc, int32_t m)
{
    int32_t p = acc * m;
    int32_t q;
    if (p >= 0)
        q = (p + (1 << (SHIFT - 1))) >> SHIFT;
    else
        q = -((-p + (1 << (SHIFT - 1))) >> SHIFT);
    q += ZP;
    if (q > 127)
        q = 127;
    if (q < -128)
        q = -128;
    return (int8_t)q;
}

static void dense(void)
{
    for (int o = 0; o < OUT; o++) {
        int32_t acc = bias[o];
        for (int i = 0; i < IN; i++)
            acc += x[i] * W[o][i];
        y[o] = requant(acc, mult[o]);
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    dense();

    for (int o = 0; o < OUT; o++)
        acc_ref[o] = 0;
    for (int i = IN - 1; i >= 0; i--)
        for (int o = 0; o < OUT; o++)
            acc_ref[o] += (int32_t)W[o][i] * (int32_t)x[i];

    uint32_t cs = 0;
    for (int o = 0; o < OUT; o++) {
        int32_t p = (acc_ref[o] + bias[o]) * mult[o];
        int32_t mag = p < 0 ? -p : p;
        int32_t q = (mag + 16384) / 32768;
        if (p < 0)
            q = -q;
        q = q + ZP;
        q = q < -128 ? -128 : (q > 127 ? 127 : q);
        if (q != y[o])
            return 8;
        cs = cs * 7u + (uint32_t)(int32_t)y[o];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
