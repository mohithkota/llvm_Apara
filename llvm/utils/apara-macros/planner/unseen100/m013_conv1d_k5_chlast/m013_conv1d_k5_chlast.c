/* Channel-last 1D convolution: in[L][CIN] int8, kernel width 5 with zero padding 2, weights w[COUT][5][CIN].
   Reference first copies the input into an explicitly zero-padded buffer, then convolves without bounds tests. */
#include <stdint.h>

#define L 24
#define CIN 8
#define COUT 16
#define KW 5
#define PAD 2

int8_t in[L][CIN];
int8_t w[COUT][KW][CIN];
int32_t out[L][COUT];
int8_t padded[L + 2 * PAD][CIN];
int32_t g_checksum;

static void init(void)
{
    for (int t = 0; t < L; t++)
        for (int c = 0; c < CIN; c++)
            in[t][c] = (int8_t)((t * 29 + c * 71 + 13) % 241 - 120);
    for (int o = 0; o < COUT; o++)
        for (int k = 0; k < KW; k++)
            for (int c = 0; c < CIN; c++)
                w[o][k][c] = (int8_t)((o * 17 + k * 47 + c * 5 + 2) % 191 - 95);
}

static void conv(void)
{
    for (int t = 0; t < L; t++)
        for (int o = 0; o < COUT; o++) {
            int32_t acc = 0;
            for (int k = 0; k < KW; k++) {
                int s = t + k - PAD;
                if (s < 0 || s >= L)
                    continue;
                for (int c = 0; c < CIN; c++)
                    acc += in[s][c] * w[o][k][c];
            }
            out[t][o] = acc;
        }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    conv();
    for (int t = 0; t < L + 2 * PAD; t++)
        for (int c = 0; c < CIN; c++)
            padded[t][c] = 0;
    for (int t = 0; t < L; t++)
        for (int c = 0; c < CIN; c++)
            padded[t + PAD][c] = in[t][c];

    uint32_t cs = 0;
    for (int o = 0; o < COUT; o++)
        for (int t = 0; t < L; t++) {
            int32_t s = 0;
            for (int c = 0; c < CIN; c++)
                for (int k = 0; k < KW; k++)
                    s += (int32_t)padded[t + k][c] * (int32_t)w[o][k][c];
            if (s != out[t][o])
                return 15;
            cs = cs * 31u + (uint32_t)s;
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
