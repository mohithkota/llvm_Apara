/* Dense layer with weights stored input-major (W[i*OUT + o]), uint8 activations and int8 weights;
   output = clamp((acc + bias) / 1024, 0, 127) stored as uint8. Reference uses while loops per output. */
#include <stdint.h>

#define IN 56
#define OUT 20

uint8_t x[IN];
int8_t W[IN * OUT];
int32_t bias[OUT];
uint8_t y[OUT];
int32_t acc[OUT];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < IN; i++)
        x[i] = (uint8_t)((i * 149 + 23) % 256);
    for (int i = 0; i < IN; i++)
        for (int o = 0; o < OUT; o++)
            W[i * OUT + o] = (int8_t)((i * 7 + o * 101 + 9) % 255 - 127);
    for (int o = 0; o < OUT; o++)
        bias[o] = (o * 4099) % 30001 - 15000;
}

static void dense(void)
{
    for (int o = 0; o < OUT; o++)
        acc[o] = bias[o];
    for (int i = 0; i < IN; i++) {
        int32_t xi = x[i];
        const int8_t *wrow = &W[i * OUT];
        for (int o = 0; o < OUT; o++)
            acc[o] += xi * wrow[o];
    }
    for (int o = 0; o < OUT; o++) {
        int32_t v = acc[o] / 1024;
        if (v < 0)
            v = 0;
        else if (v > 127)
            v = 127;
        y[o] = (uint8_t)v;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    dense();
    uint32_t cs = 0;
    int o = 0;
    while (o < OUT) {
        int32_t s = bias[o];
        int i = 0;
        while (i < IN) {
            s += (int32_t)W[i * OUT + o] * (int32_t)x[i];
            i++;
        }
        s = s / 1024;
        int32_t v = s > 127 ? 127 : s;
        v = v < 0 ? 0 : v;
        if ((uint8_t)v != y[o])
            return 11;
        cs = (cs << 5) + cs + y[o];
        o++;
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
