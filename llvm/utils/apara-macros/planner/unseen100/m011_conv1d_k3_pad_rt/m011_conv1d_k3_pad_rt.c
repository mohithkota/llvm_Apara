/* Multi-channel 1D convolution, kernel width 3, zero padding 1 ("same" length), channel-first int8 data,
   int32 bias. Channel counts and length set at run time; reference clips the tap range instead of testing bounds. */
#include <stdint.h>

#define MAXCIN 8
#define MAXCOUT 12
#define MAXL 32
#define KW 3

int g_cin, g_cout, g_len;
int8_t in[MAXCIN][MAXL];
int8_t w[MAXCOUT][MAXCIN][KW];
int32_t bias[MAXCOUT];
int32_t out[MAXCOUT][MAXL];
int32_t g_checksum;

static void init(void)
{
    for (int c = 0; c < g_cin; c++)
        for (int t = 0; t < g_len; t++)
            in[c][t] = (int8_t)((c * 43 + t * 17 + 3) % 255 - 127);
    for (int o = 0; o < g_cout; o++) {
        bias[o] = (o * 523) % 2001 - 1000;
        for (int c = 0; c < g_cin; c++)
            for (int k = 0; k < KW; k++)
                w[o][c][k] = (int8_t)((o * 31 + c * 7 + k * 59 + 1) % 127 - 63);
    }
}

static void conv1d(int cin, int cout, int len)
{
    for (int o = 0; o < cout; o++)
        for (int t = 0; t < len; t++) {
            int32_t acc = bias[o];
            for (int c = 0; c < cin; c++)
                for (int k = 0; k < KW; k++) {
                    int s = t + k - 1;
                    if (s >= 0 && s < len)
                        acc += w[o][c][k] * in[c][s];
                }
            out[o][t] = acc;
        }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_cin = 8;
    g_cout = 12;
    g_len = 29;
    init();
    conv1d(g_cin, g_cout, g_len);
    uint32_t cs = 0;
    for (int t = 0; t < g_len; t++) {
        int klo = t == 0 ? 1 : 0;
        int khi = t == g_len - 1 ? 1 : 2;
        for (int o = 0; o < g_cout; o++) {
            int32_t s = 0;
            for (int k = klo; k <= khi; k++)
                for (int c = 0; c < g_cin; c++)
                    s += (int32_t)in[c][t - 1 + k] * (int32_t)w[o][c][k];
            s += bias[o];
            if (s != out[o][t])
                return 13;
            cs = cs * 37u + (uint32_t)s;
        }
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
