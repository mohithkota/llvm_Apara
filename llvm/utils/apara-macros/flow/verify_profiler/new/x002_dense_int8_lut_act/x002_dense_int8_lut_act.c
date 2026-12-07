/* Quantised dense layer: int8 activations x int8 weights with int32 accumulation, a per-output
   bias and divisor from const tables, then a 64-entry tanh lookup table produces the int8 output. */
#include <stdint.h>

#define IN 32
#define OUT 16

static const int32_t bias[OUT] = { 120, -340, 55, 0, 910, -75, -1200, 433, 18, -64, 777, -510, 260, -9, 1500, -880 };
static const int16_t divisor[OUT] = { 2600, 2100, 2900, 2400, 3300, 2250, 3100, 2050, 2800, 2450, 2350, 2950, 2150, 2700, 3050, 2300 };
static const int8_t tanh_lut[64] = {
    -127, -126, -126, -126, -126, -126, -126, -125, -125, -124, -124, -123, -122, -121, -120, -119,
    -117, -115, -112, -109, -106, -102, -97, -91, -84, -77, -68, -59, -48, -37, -25, -13,
    0, 13, 25, 37, 48, 59, 68, 77, 84, 91, 97, 102, 106, 109, 112, 115,
    117, 119, 120, 121, 122, 123, 124, 124, 125, 125, 126, 126, 126, 126, 126, 126
};

int8_t act[IN];
int8_t w[OUT][IN];
int8_t out[OUT];
int8_t out_ref[OUT];
int32_t acc_ref[OUT];
int32_t g_checksum;

static int8_t activate(int32_t acc, int o)
{
    int32_t q = acc / divisor[o] + 32;
    if (q < 0)
        q = 0;
    if (q > 63)
        q = 63;
    return tanh_lut[q];
}

int main(void)
{
    int i, o;
    uint32_t cs = 0;
    for (i = 0; i < IN; i++)
        act[i] = (int8_t)(((i * 53 + 17) % 255) - 127);
    for (o = 0; o < OUT; o++)
        for (i = 0; i < IN; i++)
            w[o][i] = (int8_t)(((o * 97 + i * 41 + 3) % 251) - 125);

    for (o = 0; o < OUT; o++) {
        int32_t acc = bias[o];
        for (i = 0; i < IN; i++)
            acc += (int32_t)w[o][i] * act[i];
        out[o] = activate(acc, o);
    }

    /* reference: input-major accumulation, clamp written differently */
    for (o = 0; o < OUT; o++)
        acc_ref[o] = 0;
    for (i = IN - 1; i >= 0; i--) {
        int32_t a = act[i];
        for (o = 0; o < OUT; o++)
            acc_ref[o] += a * w[o][i];
    }
    for (o = 0; o < OUT; o++) {
        int32_t q = (acc_ref[o] + bias[o]) / divisor[o];
        int idx = q < -32 ? 0 : (q > 31 ? 63 : (int)q + 32);
        out_ref[o] = tanh_lut[idx];
    }

    for (o = 0; o < OUT; o++)
        cs = cs * 131u + (uint8_t)out[o];
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    for (o = 0; o < OUT; o++)
        if (out[o] != out_ref[o])
            return 2;
    return 0;
}
