/* 2D convolution 3x3, stride 2, zero padding 1, channel-last (HWC) int8 input, weights [COUT][3][3][CIN].
   Spatial size and channel counts set at run time; reference recomputes each output with channel-outer loops. */
#include <stdint.h>

#define MAXH 17
#define MAXW 17
#define MAXCIN 8
#define MAXCOUT 12
#define MAXOH ((MAXH + 1) / 2)
#define MAXOW ((MAXW + 1) / 2)

int g_h, g_w, g_cin, g_cout;
int8_t in[MAXH][MAXW][MAXCIN];
int8_t wt[MAXCOUT][3][3][MAXCIN];
int32_t out[MAXOH][MAXOW][MAXCOUT];
int32_t g_checksum;

static void init(void)
{
    for (int y = 0; y < g_h; y++)
        for (int x = 0; x < g_w; x++)
            for (int c = 0; c < g_cin; c++)
                in[y][x][c] = (int8_t)((y * 19 + x * 53 + c * 29 + 1) % 255 - 127);
    for (int o = 0; o < g_cout; o++)
        for (int ky = 0; ky < 3; ky++)
            for (int kx = 0; kx < 3; kx++)
                for (int c = 0; c < g_cin; c++)
                    wt[o][ky][kx][c] = (int8_t)((o * 13 + ky * 7 + kx * 37 + c * 61 + 4) % 113 - 56);
}

static void conv2d_s2(int h, int w, int cin, int cout)
{
    int oh = (h + 1) / 2, ow = (w + 1) / 2;
    for (int oy = 0; oy < oh; oy++)
        for (int ox = 0; ox < ow; ox++)
            for (int o = 0; o < cout; o++) {
                int32_t acc = 0;
                for (int ky = 0; ky < 3; ky++) {
                    int iy = 2 * oy + ky - 1;
                    if (iy < 0 || iy >= h)
                        continue;
                    for (int kx = 0; kx < 3; kx++) {
                        int ix = 2 * ox + kx - 1;
                        if (ix < 0 || ix >= w)
                            continue;
                        for (int c = 0; c < cin; c++)
                            acc += in[iy][ix][c] * wt[o][ky][kx][c];
                    }
                }
                out[oy][ox][o] = acc;
            }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_h = 17;
    g_w = 17;
    g_cin = 8;
    g_cout = 12;
    init();
    conv2d_s2(g_h, g_w, g_cin, g_cout);

    int oh = (g_h + 1) / 2, ow = (g_w + 1) / 2;
    uint32_t cs = 0;
    for (int o = 0; o < g_cout; o++)
        for (int oy = 0; oy < oh; oy++)
            for (int ox = 0; ox < ow; ox++) {
                int32_t s = 0;
                for (int c = 0; c < g_cin; c++) {
                    int iy = 2 * oy - 1;
                    for (int ky = 0; ky < 3; ky++, iy++) {
                        int ix = 2 * ox - 1;
                        for (int kx = 0; kx < 3; kx++, ix++) {
                            if (iy >= 0 && iy < g_h && ix >= 0 && ix < g_w)
                                s += (int32_t)wt[o][ky][kx][c] * (int32_t)in[iy][ix][c];
                        }
                    }
                }
                if (s != out[oy][ox][o])
                    return 18;
                cs = cs * 31u + (uint32_t)s;
            }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
