/* Pointwise (1x1) convolution on a CHW uint8 tensor with input zero point 128 and int8 weights:
   out[o][p] = sum_c (in[c][p] - 128) * w[o][c]. Channels and spatial size set at run time; reference is pixel-outer. */
#include <stdint.h>

#define MAXCIN 32
#define MAXCOUT 24
#define MAXP 72
#define ZP 128

int g_cin, g_cout, g_h, g_w;
uint8_t in[MAXCIN][MAXP];
int8_t wt[MAXCOUT][MAXCIN];
int32_t out[MAXCOUT][MAXP];
int32_t g_checksum;

static void init(int np)
{
    for (int c = 0; c < g_cin; c++)
        for (int p = 0; p < np; p++)
            in[c][p] = (uint8_t)((c * 101 + p * 7 + 13) % 256);
    for (int o = 0; o < g_cout; o++)
        for (int c = 0; c < g_cin; c++)
            wt[o][c] = (int8_t)((o * 43 + c * 19 + 6) % 255 - 127);
}

static void pointwise(int cin, int cout, int np)
{
    for (int o = 0; o < cout; o++) {
        for (int p = 0; p < np; p++)
            out[o][p] = 0;
        for (int c = 0; c < cin; c++) {
            int32_t wv = wt[o][c];
            for (int p = 0; p < np; p++)
                out[o][p] += ((int32_t)in[c][p] - ZP) * wv;
        }
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_cin = 32;
    g_cout = 24;
    g_h = 8;
    g_w = 9;
    int np = g_h * g_w;
    init(np);
    pointwise(g_cin, g_cout, np);

    uint32_t cs = 0;
    for (int yy = 0; yy < g_h; yy++)
        for (int xx = 0; xx < g_w; xx++) {
            int p = yy * g_w + xx;
            for (int o = 0; o < g_cout; o++) {
                int32_t raw = 0, wsum = 0;
                for (int c = g_cin - 1; c >= 0; c--) {
                    raw += (int32_t)in[c][p] * wt[o][c];
                    wsum += wt[o][c];
                }
                int32_t s = raw - ZP * wsum;
                if (s != out[o][p])
                    return 20;
                cs = cs * 31u + (uint32_t)s;
            }
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
