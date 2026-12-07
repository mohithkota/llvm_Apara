/* Depthwise 3x3 convolution with stride 2 and zero padding 1 on a channel-last (HWC) int16 tensor, int8 weights.
   Channels and spatial size set at run time; reference builds each output from per-channel tap lists in tap-outer order. */
#include <stdint.h>

#define MAXH 13
#define MAXW 13
#define MAXC 16
#define MAXOH ((MAXH + 1) / 2)
#define MAXOW ((MAXW + 1) / 2)

int g_h, g_w, g_c;
int16_t in[MAXH][MAXW][MAXC];
int8_t wt[3][3][MAXC];
int32_t out[MAXOH][MAXOW][MAXC];
int32_t ref[MAXOH][MAXOW][MAXC];
int32_t g_checksum;

static void init(void)
{
    for (int y = 0; y < g_h; y++)
        for (int x = 0; x < g_w; x++)
            for (int c = 0; c < g_c; c++)
                in[y][x][c] = (int16_t)((y * 211 + x * 97 + c * 389 + 5) % 4001 - 2000);
    for (int ky = 0; ky < 3; ky++)
        for (int kx = 0; kx < 3; kx++)
            for (int c = 0; c < g_c; c++)
                wt[ky][kx][c] = (int8_t)((ky * 67 + kx * 29 + c * 13 + 1) % 255 - 127);
}

static void dw_s2(int h, int w, int nc)
{
    int oh = (h + 1) / 2, ow = (w + 1) / 2;
    for (int oy = 0; oy < oh; oy++)
        for (int ox = 0; ox < ow; ox++)
            for (int c = 0; c < nc; c++) {
                int32_t acc = 0;
                for (int ky = 0; ky < 3; ky++)
                    for (int kx = 0; kx < 3; kx++) {
                        int iy = oy * 2 - 1 + ky;
                        int ix = ox * 2 - 1 + kx;
                        if (iy >= 0 && iy < h && ix >= 0 && ix < w)
                            acc += in[iy][ix][c] * wt[ky][kx][c];
                    }
                out[oy][ox][c] = acc;
            }
}

static void reference(int h, int w, int nc)
{
    int oh = (h + 1) / 2, ow = (w + 1) / 2;
    for (int oy = 0; oy < oh; oy++)
        for (int ox = 0; ox < ow; ox++)
            for (int c = 0; c < nc; c++)
                ref[oy][ox][c] = 0;
    for (int ky = 0; ky < 3; ky++)
        for (int kx = 0; kx < 3; kx++)
            for (int oy = 0; oy < oh; oy++) {
                int iy = 2 * oy + ky - 1;
                if (iy < 0 || iy >= h)
                    continue;
                for (int ox = 0; ox < ow; ox++) {
                    int ix = 2 * ox + kx - 1;
                    if (ix < 0 || ix >= w)
                        continue;
                    const int16_t *src = in[iy][ix];
                    const int8_t *wk = wt[ky][kx];
                    int32_t *dst = ref[oy][ox];
                    for (int c = 0; c < nc; c++)
                        dst[c] += (int32_t)src[c] * wk[c];
                }
            }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_h = 13;
    g_w = 13;
    g_c = 16;
    init();
    dw_s2(g_h, g_w, g_c);
    reference(g_h, g_w, g_c);
    int oh = (g_h + 1) / 2, ow = (g_w + 1) / 2;
    uint32_t cs = 0;
    for (int oy = 0; oy < oh; oy++)
        for (int ox = 0; ox < ow; ox++)
            for (int c = 0; c < g_c; c++) {
                if (out[oy][ox][c] != ref[oy][ox][c])
                    return 21;
                cs = cs * 31u + (uint32_t)out[oy][ox][c];
            }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
