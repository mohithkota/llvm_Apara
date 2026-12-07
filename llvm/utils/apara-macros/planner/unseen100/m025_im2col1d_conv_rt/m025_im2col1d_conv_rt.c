/* 1D convolution by im2col: unfold int8 channel-first input (CIN x len, kernel 5, padding 2) into a
   [CIN*5][len] matrix, then multiply by weights [COUT][CIN*5]. Sizes set at run time; reference is a direct conv. */
#include <stdint.h>

#define MAXCIN 8
#define MAXCOUT 16
#define MAXL 32
#define KW 5
#define PAD 2

int g_cin, g_cout, g_len;
int8_t x[MAXCIN][MAXL];
int8_t wt[MAXCOUT][MAXCIN * KW];
int8_t col[MAXCIN * KW][MAXL];
int32_t out[MAXCOUT][MAXL];
int32_t g_checksum;

static void init(void)
{
    for (int c = 0; c < g_cin; c++)
        for (int t = 0; t < g_len; t++)
            x[c][t] = (int8_t)((c * 67 + t * 41 + 5) % 255 - 127);
    for (int o = 0; o < g_cout; o++)
        for (int r = 0; r < g_cin * KW; r++)
            wt[o][r] = (int8_t)((o * 29 + r * 17 + 3) % 199 - 99);
}

static void im2col(int cin, int len)
{
    for (int c = 0; c < cin; c++)
        for (int k = 0; k < KW; k++)
            for (int t = 0; t < len; t++) {
                int s = t + k - PAD;
                col[c * KW + k][t] = (s >= 0 && s < len) ? x[c][s] : 0;
            }
}

static void gemm(int cout, int rows, int len)
{
    for (int o = 0; o < cout; o++) {
        for (int t = 0; t < len; t++)
            out[o][t] = 0;
        for (int r = 0; r < rows; r++) {
            int32_t wv = wt[o][r];
            for (int t = 0; t < len; t++)
                out[o][t] += wv * col[r][t];
        }
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_cin = 8;
    g_cout = 16;
    g_len = 27;
    init();
    im2col(g_cin, g_len);
    gemm(g_cout, g_cin * KW, g_len);

    uint32_t cs = 0;
    for (int t = 0; t < g_len; t++)
        for (int o = 0; o < g_cout; o++) {
            int32_t s = 0;
            for (int c = 0; c < g_cin; c++) {
                int s0 = t - PAD;
                for (int k = 0; k < KW; k++, s0++)
                    if (s0 >= 0 && s0 < g_len)
                        s += (int32_t)x[c][s0] * wt[o][c * KW + k];
            }
            if (s != out[o][t])
                return 28;
            cs = cs * 31u + (uint32_t)s;
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
