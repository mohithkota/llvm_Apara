/* 3x3 box (mean) filter on a 40x32 uint8 image; border pixels are copied unchanged.
   Direct 9-tap loop checked against a separable version (horizontal 3-sums into an int16
   buffer, then vertical 3-sums). */
#include <stdint.h>

#define W 40
#define H 32

uint8_t g_img[H * W];
uint8_t g_out[H * W];
int16_t g_hs[H * W];
uint8_t g_ref[H * W];
int32_t g_checksum;

static void init(void)
{
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            g_img[y * W + x] = (uint8_t)((x * 13 + y * 29 + ((x * y) % 7) * 17) & 0xFF);
}

static void box(void)
{
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            if (y == 0 || y == H - 1 || x == 0 || x == W - 1) {
                g_out[y * W + x] = g_img[y * W + x];
                continue;
            }
            int s = 0;
            for (int dy = -1; dy <= 1; dy++)
                for (int dx = -1; dx <= 1; dx++)
                    s += g_img[(y + dy) * W + x + dx];
            g_out[y * W + x] = (uint8_t)(s / 9);
        }
    }
}

static void separable(void)
{
    for (int y = 0; y < H; y++) {
        const uint8_t *row = g_img + y * W;
        for (int x = 1; x < W - 1; x++)
            g_hs[y * W + x] = (int16_t)(row[x - 1] + row[x] + row[x + 1]);
    }
    for (int x = 0; x < W; x++) {
        g_ref[x] = g_img[x];
        g_ref[(H - 1) * W + x] = g_img[(H - 1) * W + x];
    }
    for (int y = 1; y < H - 1; y++) {
        g_ref[y * W] = g_img[y * W];
        g_ref[y * W + W - 1] = g_img[y * W + W - 1];
        for (int x = 1; x < W - 1; x++) {
            int s = g_hs[(y - 1) * W + x] + g_hs[y * W + x] + g_hs[(y + 1) * W + x];
            g_ref[y * W + x] = (uint8_t)(s / 9);
        }
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    box();
    separable();
    int32_t cs = 0;
    for (int i = 0; i < H * W; i++)
        cs += g_out[i] * (i % 13 + 1);
    g_checksum = cs;
    for (int i = 0; i < H * W; i++)
        if (g_out[i] != g_ref[i])
            return 1 + i % 100;
        /* KERNEL END */
return 0;
}
