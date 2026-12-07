/* Two-layer int16 MLP: h = clamp((W1 x + b1) / 64, 0, 255), y = W2 h + b2, all layer sizes set at run time.
   Reference computes both layers in input-outer (column) order into separate arrays. */
#include <stdint.h>

#define MAXIN 48
#define MAXHID 32
#define MAXOUT 16

int g_in, g_hid, g_out;
int16_t x[MAXIN];
int16_t W1[MAXHID][MAXIN];
int32_t b1[MAXHID];
int16_t W2[MAXOUT][MAXHID];
int32_t b2[MAXOUT];
int32_t h[MAXHID];
int32_t y[MAXOUT];
int32_t hr[MAXHID];
int32_t yr[MAXOUT];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < g_in; i++)
        x[i] = (int16_t)((i * 61 + 5) % 201 - 100);
    for (int o = 0; o < g_hid; o++) {
        b1[o] = (o * 211) % 1201 - 300;
        for (int i = 0; i < g_in; i++)
            W1[o][i] = (int16_t)((o * 13 + i * 29 + 1) % 101 - 50);
    }
    for (int o = 0; o < g_out; o++) {
        b2[o] = (o * 907) % 5001 - 2500;
        for (int i = 0; i < g_hid; i++)
            W2[o][i] = (int16_t)((o * 37 + i * 7 + 2) % 101 - 50);
    }
}

static void forward(int nin, int nhid, int nout)
{
    for (int o = 0; o < nhid; o++) {
        int32_t acc = b1[o];
        for (int i = 0; i < nin; i++)
            acc += x[i] * W1[o][i];
        acc /= 64;
        if (acc < 0)
            acc = 0;
        if (acc > 255)
            acc = 255;
        h[o] = acc;
    }
    for (int o = 0; o < nout; o++) {
        int32_t acc = b2[o];
        for (int i = 0; i < nhid; i++)
            acc += h[i] * W2[o][i];
        y[o] = acc;
    }
}

static void reference(int nin, int nhid, int nout)
{
    for (int o = 0; o < nhid; o++)
        hr[o] = 0;
    for (int i = 0; i < nin; i++)
        for (int o = 0; o < nhid; o++)
            hr[o] += (int32_t)W1[o][i] * x[i];
    for (int o = 0; o < nhid; o++) {
        int32_t v = (hr[o] + b1[o]) / 64;
        hr[o] = v < 0 ? 0 : (v > 255 ? 255 : v);
    }
    for (int o = 0; o < nout; o++)
        yr[o] = b2[o];
    for (int i = 0; i < nhid; i++)
        for (int o = 0; o < nout; o++)
            yr[o] += (int32_t)W2[o][i] * hr[i];
}

int main(void)
{
    /* KERNEL BEGIN */

    g_in = 45;
    g_hid = 29;
    g_out = 13;
    init();
    forward(g_in, g_hid, g_out);
    reference(g_in, g_hid, g_out);
    uint32_t cs = 0;
    for (int o = 0; o < g_hid; o++)
        if (h[o] != hr[o])
            return 9;
    for (int o = 0; o < g_out; o++) {
        if (y[o] != yr[o])
            return 10;
        cs = cs * 31u + (uint32_t)y[o];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
