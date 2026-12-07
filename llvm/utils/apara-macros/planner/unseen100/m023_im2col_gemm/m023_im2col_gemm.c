/* Convolution by im2col: unfold a CHW int8 input (8 channels, 6x6, 3x3 kernel, padding 1) into a
   [72][36] column matrix, then multiply by the [12][72] weight matrix. Reference is a direct convolution. */
#include <stdint.h>

#define CIN 8
#define COUT 12
#define H 6
#define W 6
#define KK (CIN * 9)
#define NP (H * W)

int8_t in[CIN][H][W];
int8_t wt[COUT][KK];        /* row index o, column index c*9 + ky*3 + kx */
int8_t col[KK][NP];
int32_t out[COUT][NP];
int32_t g_checksum;

static void init(void)
{
    for (int c = 0; c < CIN; c++)
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++)
                in[c][y][x] = (int8_t)((c * 71 + y * 23 + x * 13 + 1) % 255 - 127);
    for (int o = 0; o < COUT; o++)
        for (int r = 0; r < KK; r++)
            wt[o][r] = (int8_t)((o * 37 + r * 11 + 7) % 241 - 120);
}

static void im2col(void)
{
    for (int c = 0; c < CIN; c++)
        for (int ky = 0; ky < 3; ky++)
            for (int kx = 0; kx < 3; kx++) {
                int r = c * 9 + ky * 3 + kx;
                for (int y = 0; y < H; y++)
                    for (int x = 0; x < W; x++) {
                        int iy = y + ky - 1, ix = x + kx - 1;
                        int8_t v = 0;
                        if (iy >= 0 && iy < H && ix >= 0 && ix < W)
                            v = in[c][iy][ix];
                        col[r][y * W + x] = v;
                    }
            }
}

static void gemm(void)
{
    for (int o = 0; o < COUT; o++)
        for (int p = 0; p < NP; p++) {
            int32_t acc = 0;
            for (int r = 0; r < KK; r++)
                acc += wt[o][r] * col[r][p];
            out[o][p] = acc;
        }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    im2col();
    gemm();
    uint32_t cs = 0;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            for (int o = 0; o < COUT; o++) {
                int32_t s = 0;
                for (int c = 0; c < CIN; c++)
                    for (int iy = y - 1; iy <= y + 1; iy++) {
                        if (iy < 0 || iy >= H)
                            continue;
                        for (int ix = x - 1; ix <= x + 1; ix++) {
                            if (ix < 0 || ix >= W)
                                continue;
                            s += (int32_t)in[c][iy][ix] * wt[o][c * 9 + (iy - y + 1) * 3 + (ix - x + 1)];
                        }
                    }
                if (s != out[o][y * W + x])
                    return 25;
                cs = cs * 31u + (uint32_t)s;
            }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
