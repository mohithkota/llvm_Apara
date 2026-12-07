/* 3x3 average pooling, stride 1, padding 1, CHW uint8 16x16 x 8 channels, dividing by the number of real
   (non-padded) pixels with rounding. Reference uses a per-channel summed-area table. */
#include <stdint.h>

#define C 8
#define H 16
#define W 16

uint8_t in[C][H][W];
uint8_t out[C][H][W];
int32_t sat[H + 1][W + 1];
int32_t g_checksum;

static void init(void)
{
    for (int c = 0; c < C; c++)
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++)
                in[c][y][x] = (uint8_t)((c * 53 + y * 17 + x * 29 + (y ^ x) * 7) % 256);
}

static void avgpool(void)
{
    for (int c = 0; c < C; c++)
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) {
                int32_t sum = 0, cnt = 0;
                for (int dy = -1; dy <= 1; dy++)
                    for (int dx = -1; dx <= 1; dx++) {
                        int iy = y + dy, ix = x + dx;
                        if (iy >= 0 && iy < H && ix >= 0 && ix < W) {
                            sum += in[c][iy][ix];
                            cnt++;
                        }
                    }
                out[c][y][x] = (uint8_t)((sum + cnt / 2) / cnt);
            }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    avgpool();
    uint32_t cs = 0;
    for (int c = 0; c < C; c++) {
        for (int x = 0; x <= W; x++)
            sat[0][x] = 0;
        for (int y = 1; y <= H; y++) {
            int32_t row = 0;
            sat[y][0] = 0;
            for (int x = 1; x <= W; x++) {
                row += in[c][y - 1][x - 1];
                sat[y][x] = sat[y - 1][x] + row;
            }
        }
        for (int y = 0; y < H; y++) {
            int y0 = y == 0 ? 0 : y - 1;
            int y1 = y == H - 1 ? H : y + 2;
            for (int x = 0; x < W; x++) {
                int x0 = x == 0 ? 0 : x - 1;
                int x1 = x == W - 1 ? W : x + 2;
                int32_t s = sat[y1][x1] - sat[y0][x1] - sat[y1][x0] + sat[y0][x0];
                int32_t n = (y1 - y0) * (x1 - x0);
                int32_t a = (2 * s + n) / (2 * n);
                if (a != out[c][y][x])
                    return 24;
                cs = cs * 31u + (uint32_t)a;
            }
        }
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
