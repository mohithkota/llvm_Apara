/* Fully-connected layer y = ReLU(W x + b) with int8 weights/inputs and int32 bias/accumulators (32 outputs, 48 inputs).
   Reference accumulates column by column (input-outer order) and applies ReLU afterwards. */
#include <stdint.h>

#define OUT 32
#define IN 48

int8_t W[OUT][IN];
int8_t x[IN];
int32_t bias[OUT];
int32_t y[OUT];
int32_t yr[OUT];
int32_t g_checksum;

static void init(void)
{
    for (int o = 0; o < OUT; o++) {
        for (int i = 0; i < IN; i++)
            W[o][i] = (int8_t)((o * 29 + i * 37 + 13) % 255 - 127);
        bias[o] = (o * 977) % 4001 - 2000;
    }
    for (int i = 0; i < IN; i++)
        x[i] = (int8_t)((i * 73 + 19) % 200 - 100);
}

static void dense_relu(void)
{
    for (int o = 0; o < OUT; o++) {
        int32_t acc = bias[o];
        for (int i = 0; i < IN; i++)
            acc += W[o][i] * x[i];
        y[o] = acc > 0 ? acc : 0;
    }
}

static void reference(void)
{
    for (int o = 0; o < OUT; o++)
        yr[o] = bias[o];
    for (int i = 0; i < IN; i++) {
        int32_t xi = x[i];
        for (int o = 0; o < OUT; o++)
            yr[o] += xi * W[o][i];
    }
    for (int o = 0; o < OUT; o++)
        if (yr[o] < 0)
            yr[o] = 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    dense_relu();
    reference();
    uint32_t cs = 0;
    for (int o = 0; o < OUT; o++) {
        if (y[o] != yr[o])
            return 6;
        cs = cs * 31u + (uint32_t)y[o];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
