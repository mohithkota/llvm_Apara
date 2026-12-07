/* 5x5 box blur of a uint8 image with edge replication: neighbour coordinates are clamped into
   the image with min/max. Checked against a separable two-pass blur. */
#include <stdint.h>

#define H 24
#define W 30
#define R 2

uint8_t img[H][W];
uint8_t blur[H][W];
uint16_t rowsum[H][W];
int32_t g_checksum;

static int imin(int a, int b) { return a < b ? a : b; }
static int imax(int a, int b) { return a > b ? a : b; }

int main(void)
{
    int y, x, dy, dx;
    uint32_t cs = 0;

    for (y = 0; y < H; y++)
        for (x = 0; x < W; x++)
            img[y][x] = (uint8_t)((x * x * 3 + y * 47 + 101) % 256);

    for (y = 0; y < H; y++)
        for (x = 0; x < W; x++) {
            int s = 0;
            for (dy = -R; dy <= R; dy++) {
                int yy = imin(imax(y + dy, 0), H - 1);
                for (dx = -R; dx <= R; dx++) {
                    int xx = imin(imax(x + dx, 0), W - 1);
                    s += img[yy][xx];
                }
            }
            blur[y][x] = (uint8_t)(s / 25);
        }

    /* reference: horizontal pass then vertical pass, clamping written as if/else */
    for (y = 0; y < H; y++)
        for (x = 0; x < W; x++) {
            unsigned s = 0;
            int k = x - R;
            while (k <= x + R) {
                int c = k;
                if (c < 0)
                    c = 0;
                else if (c >= W)
                    c = W - 1;
                s += img[y][c];
                k++;
            }
            rowsum[y][x] = (uint16_t)s;
        }
    for (x = W - 1; x >= 0; x--)
        for (y = H - 1; y >= 0; y--) {
            unsigned s = 0;
            int k;
            for (k = y - R; k <= y + R; k++) {
                int r = k < 0 ? 0 : (k > H - 1 ? H - 1 : k);
                s += rowsum[r][x];
            }
            if (blur[y][x] != s / 25u)
                return 9;
        }

    for (y = 0; y < H; y++)
        for (x = 0; x < W; x++)
            cs = cs * 5u + blur[y][x];
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    return 0;
}
