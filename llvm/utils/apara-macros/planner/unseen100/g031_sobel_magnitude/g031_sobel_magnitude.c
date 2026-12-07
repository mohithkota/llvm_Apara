/* Sobel edge magnitude approximation |gx| + |gy| clipped to 255 on a 40x30 uint8 image, border
   pixels set to 0. Hand-expanded taps checked against a version that walks run-time filled 3x3
   weight arrays through three row pointers. */
#include <stdint.h>

#define W 40
#define H 30

uint8_t g_img[H * W];
uint8_t g_out[H * W];
uint8_t g_ref[H * W];
int8_t g_kx[9];
int8_t g_ky[9];
int32_t g_checksum;

static void init(void)
{
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            int v = (x < 20 ? 40 : 200) + ((x * y) % 23) - (y > 15 ? 30 : 0);
            if ((x - 20) * (x - 20) + (y - 12) * (y - 12) < 36)
                v = 250;
            g_img[y * W + x] = (uint8_t)v;
        }
}

static void sobel(void)
{
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            if (y == 0 || x == 0 || y == H - 1 || x == W - 1) {
                g_out[y * W + x] = 0;
                continue;
            }
            int p00 = g_img[(y - 1) * W + x - 1], p01 = g_img[(y - 1) * W + x], p02 = g_img[(y - 1) * W + x + 1];
            int p10 = g_img[y * W + x - 1], p12 = g_img[y * W + x + 1];
            int p20 = g_img[(y + 1) * W + x - 1], p21 = g_img[(y + 1) * W + x], p22 = g_img[(y + 1) * W + x + 1];
            int gx = (p02 + 2 * p12 + p22) - (p00 + 2 * p10 + p20);
            int gy = (p20 + 2 * p21 + p22) - (p00 + 2 * p01 + p02);
            int m = (gx < 0 ? -gx : gx) + (gy < 0 ? -gy : gy);
            g_out[y * W + x] = (uint8_t)(m > 255 ? 255 : m);
        }
}

static int check(void)
{
    for (int k = 0; k < 9; k++) {
        int r = k / 3, c = k % 3;
        int wgt = (r == 1 || c == 1) ? 2 : 1;
        g_kx[k] = (int8_t)(c == 1 ? 0 : (c == 0 ? -wgt : wgt));
        wgt = (c == 1) ? 2 : 1;
        g_ky[k] = (int8_t)(r == 1 ? 0 : (r == 0 ? -wgt : wgt));
    }
    for (int i = 0; i < W * H; i++)
        g_ref[i] = 0;
    for (int y = 1; y < H - 1; y++) {
        const uint8_t *rows[3];
        rows[0] = g_img + (y - 1) * W;
        rows[1] = g_img + y * W;
        rows[2] = g_img + (y + 1) * W;
        for (int x = 1; x < W - 1; x++) {
            int gx = 0, gy = 0;
            for (int r = 0; r < 3; r++)
                for (int c = 0; c < 3; c++) {
                    int p = rows[r][x - 1 + c];
                    gx += g_kx[r * 3 + c] * p;
                    gy += g_ky[r * 3 + c] * p;
                }
            if (gx < 0)
                gx = -gx;
            if (gy < 0)
                gy = -gy;
            int m = gx + gy;
            if (m > 255)
                m = 255;
            g_ref[y * W + x] = (uint8_t)m;
        }
    }
    for (int i = 0; i < W * H; i++)
        if (g_ref[i] != g_out[i])
            return 1 + i % 100;
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    sobel();
    int32_t cs = 0;
    for (int i = 0; i < W * H; i++)
        cs += g_out[i] * (1 + i % 7);
    g_checksum = cs;
        /* KERNEL END */
return check();
}
