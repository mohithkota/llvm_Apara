/* 2D convolution, 3x3 kernel, stride 1, zero padding 1, channel-first (CHW) int8 tensors, 8 -> 8 channels, 12x12.
   Reference scatters each weight over the whole output plane (weight-outer order) into a separate array. */
#include <stdint.h>

#define CIN 8
#define COUT 8
#define H 12
#define W 12

int8_t in[CIN][H][W];
int8_t wt[COUT][CIN][3][3];
int32_t out[COUT][H][W];
int32_t ref[COUT][H][W];
int32_t g_checksum;

static void init(void)
{
    for (int c = 0; c < CIN; c++)
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++)
                in[c][y][x] = (int8_t)((c * 57 + y * 13 + x * 31 + 7) % 251 - 125);
    for (int o = 0; o < COUT; o++)
        for (int c = 0; c < CIN; c++)
            for (int ky = 0; ky < 3; ky++)
                for (int kx = 0; kx < 3; kx++)
                    wt[o][c][ky][kx] = (int8_t)((o * 23 + c * 11 + ky * 41 + kx * 3 + 5) % 129 - 64);
}

static void conv2d(void)
{
    for (int o = 0; o < COUT; o++)
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) {
                int32_t acc = 0;
                for (int c = 0; c < CIN; c++)
                    for (int ky = 0; ky < 3; ky++) {
                        int iy = y + ky - 1;
                        if (iy < 0 || iy >= H)
                            continue;
                        for (int kx = 0; kx < 3; kx++) {
                            int ix = x + kx - 1;
                            if (ix < 0 || ix >= W)
                                continue;
                            acc += in[c][iy][ix] * wt[o][c][ky][kx];
                        }
                    }
                out[o][y][x] = acc;
            }
}

static void reference(void)
{
    for (int o = 0; o < COUT; o++)
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++)
                ref[o][y][x] = 0;
    for (int o = 0; o < COUT; o++)
        for (int c = 0; c < CIN; c++)
            for (int ky = 0; ky < 3; ky++)
                for (int kx = 0; kx < 3; kx++) {
                    int32_t wv = wt[o][c][ky][kx];
                    int ylo = ky == 0 ? 1 : 0, yhi = ky == 2 ? H - 1 : H;
                    int xlo = kx == 0 ? 1 : 0, xhi = kx == 2 ? W - 1 : W;
                    for (int y = ylo; y < yhi; y++)
                        for (int x = xlo; x < xhi; x++)
                            ref[o][y][x] += wv * in[c][y + ky - 1][x + kx - 1];
                }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    conv2d();
    reference();
    uint32_t cs = 0;
    for (int o = 0; o < COUT; o++)
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) {
                if (out[o][y][x] != ref[o][y][x])
                    return 17;
                cs = cs * 31u + (uint32_t)out[o][y][x];
            }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
