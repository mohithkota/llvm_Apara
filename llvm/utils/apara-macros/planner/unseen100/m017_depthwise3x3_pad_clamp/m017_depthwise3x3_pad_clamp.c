/* Depthwise 3x3 convolution, stride 1, zero padding 1, CHW int8 data, 16 channels of 12x12, per-channel bias,
   output clamped to [0, 6000]. Reference computes each element from a clipped window range. */
#include <stdint.h>

#define C 16
#define H 12
#define W 12
#define CLAMP_HI 6000

int8_t in[C][H][W];
int8_t wt[C][3][3];
int32_t bias[C];
int32_t out[C][H][W];
int32_t g_checksum;

static void init(void)
{
    for (int c = 0; c < C; c++) {
        bias[c] = (c * 397) % 801 - 400;
        for (int ky = 0; ky < 3; ky++)
            for (int kx = 0; kx < 3; kx++)
                wt[c][ky][kx] = (int8_t)((c * 31 + ky * 17 + kx * 5 + 3) % 61 - 30);
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++)
                in[c][y][x] = (int8_t)((c * 7 + y * 59 + x * 23 + 11) % 255 - 127);
    }
}

static void depthwise(void)
{
    for (int c = 0; c < C; c++)
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) {
                int32_t acc = bias[c];
                for (int ky = -1; ky <= 1; ky++)
                    for (int kx = -1; kx <= 1; kx++) {
                        int iy = y + ky, ix = x + kx;
                        if (iy >= 0 && iy < H && ix >= 0 && ix < W)
                            acc += in[c][iy][ix] * wt[c][ky + 1][kx + 1];
                    }
                if (acc < 0)
                    acc = 0;
                if (acc > CLAMP_HI)
                    acc = CLAMP_HI;
                out[c][y][x] = acc;
            }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    depthwise();
    uint32_t cs = 0;
    for (int y = 0; y < H; y++) {
        int y0 = y > 0 ? y - 1 : 0;
        int y1 = y < H - 1 ? y + 1 : H - 1;
        for (int x = 0; x < W; x++) {
            int x0 = x > 0 ? x - 1 : 0;
            int x1 = x < W - 1 ? x + 1 : W - 1;
            for (int c = 0; c < C; c++) {
                int32_t s = 0;
                for (int iy = y0; iy <= y1; iy++)
                    for (int ix = x0; ix <= x1; ix++)
                        s += (int32_t)wt[c][iy - y + 1][ix - x + 1] * (int32_t)in[c][iy][ix];
                s += bias[c];
                int32_t v = s > CLAMP_HI ? CLAMP_HI : s;
                if (v < 0)
                    v = 0;
                if (v != out[c][y][x])
                    return 19;
                cs = cs * 31u + (uint32_t)v;
            }
        }
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
