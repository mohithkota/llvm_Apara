/* 2D convolution 3x3 valid (no padding), CHW int8 10x10 input, 8 -> 8 channels, bias, then requantize to int8:
   ReLU, multiply by 9, shift right by 10, clamp to 127. Reference computes with kx-outer order and division. */
#include <stdint.h>

#define CIN 8
#define COUT 8
#define H 10
#define W 10
#define OH (H - 2)
#define OW (W - 2)
#define QMUL 9
#define QSHIFT 10

int8_t in[CIN][H][W];
int8_t wt[COUT][CIN][3][3];
int32_t bias[COUT];
int8_t out[COUT][OH][OW];
int32_t acc_ref[COUT][OH][OW];
int32_t g_checksum;

static void init(void)
{
    for (int c = 0; c < CIN; c++)
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++)
                in[c][y][x] = (int8_t)((c * 83 + y * 37 + x * 11 + 9) % 255 - 127);
    for (int o = 0; o < COUT; o++) {
        bias[o] = (o * 1231) % 6001 - 3000;
        for (int c = 0; c < CIN; c++)
            for (int ky = 0; ky < 3; ky++)
                for (int kx = 0; kx < 3; kx++)
                    wt[o][c][ky][kx] = (int8_t)((o * 5 + c * 61 + ky * 19 + kx * 43 + 2) % 101 - 50);
    }
}

static void conv_requant(void)
{
    for (int o = 0; o < COUT; o++)
        for (int y = 0; y < OH; y++)
            for (int x = 0; x < OW; x++) {
                int32_t acc = bias[o];
                for (int c = 0; c < CIN; c++)
                    for (int ky = 0; ky < 3; ky++)
                        for (int kx = 0; kx < 3; kx++)
                            acc += in[c][y + ky][x + kx] * wt[o][c][ky][kx];
                if (acc < 0)
                    acc = 0;
                acc = (acc * QMUL) >> QSHIFT;
                if (acc > 127)
                    acc = 127;
                out[o][y][x] = (int8_t)acc;
            }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    conv_requant();

    for (int o = 0; o < COUT; o++)
        for (int y = 0; y < OH; y++)
            for (int x = 0; x < OW; x++)
                acc_ref[o][y][x] = bias[o];
    for (int kx = 0; kx < 3; kx++)
        for (int ky = 0; ky < 3; ky++)
            for (int c = 0; c < CIN; c++)
                for (int o = 0; o < COUT; o++)
                    for (int y = 0; y < OH; y++)
                        for (int x = 0; x < OW; x++)
                            acc_ref[o][y][x] += (int32_t)wt[o][c][ky][kx] * in[c][y + ky][x + kx];

    uint32_t cs = 0;
    for (int o = 0; o < COUT; o++)
        for (int y = 0; y < OH; y++)
            for (int x = 0; x < OW; x++) {
                int32_t a = acc_ref[o][y][x];
                int32_t q = a > 0 ? (a * QMUL) / 1024 : 0;
                q = q < 127 ? q : 127;
                if (q != out[o][y][x])
                    return 22;
                cs = cs * 31u + (uint32_t)q;
            }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
