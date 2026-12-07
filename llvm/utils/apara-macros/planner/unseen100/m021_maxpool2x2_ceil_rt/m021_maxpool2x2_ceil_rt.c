/* 2x2 max pooling with stride 2 on CHW int8 data, ceil mode: the last row/column window may be partial.
   Sizes set at run time (odd 15x15); reference scatters every input into its window with a running max. */
#include <stdint.h>

#define MAXC 8
#define MAXH 15
#define MAXW 15
#define MAXOH ((MAXH + 1) / 2)
#define MAXOW ((MAXW + 1) / 2)

int g_c, g_h, g_w;
int8_t in[MAXC][MAXH][MAXW];
int8_t out[MAXC][MAXOH][MAXOW];
int8_t ref[MAXC][MAXOH][MAXOW];
int32_t g_checksum;

static void init(void)
{
    for (int c = 0; c < g_c; c++)
        for (int y = 0; y < g_h; y++)
            for (int x = 0; x < g_w; x++)
                in[c][y][x] = (int8_t)((c * 97 + y * 41 + x * 67 + y * x + 3) % 256 - 128);
}

static void maxpool(int nc, int h, int w)
{
    int oh = (h + 1) / 2, ow = (w + 1) / 2;
    for (int c = 0; c < nc; c++)
        for (int oy = 0; oy < oh; oy++)
            for (int ox = 0; ox < ow; ox++) {
                int m = -128;
                for (int dy = 0; dy < 2; dy++)
                    for (int dx = 0; dx < 2; dx++) {
                        int iy = 2 * oy + dy, ix = 2 * ox + dx;
                        if (iy < h && ix < w && in[c][iy][ix] > m)
                            m = in[c][iy][ix];
                    }
                out[c][oy][ox] = (int8_t)m;
            }
}

static void reference(int nc, int h, int w)
{
    int oh = (h + 1) / 2, ow = (w + 1) / 2;
    for (int c = 0; c < nc; c++)
        for (int oy = 0; oy < oh; oy++)
            for (int ox = 0; ox < ow; ox++)
                ref[c][oy][ox] = INT8_MIN;
    for (int c = 0; c < nc; c++) {
        int y = 0;
        while (y < h) {
            int x = 0;
            while (x < w) {
                int8_t v = in[c][y][x];
                int8_t *d = &ref[c][y >> 1][x >> 1];
                if (v > *d)
                    *d = v;
                x++;
            }
            y++;
        }
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_c = 8;
    g_h = 15;
    g_w = 15;
    init();
    maxpool(g_c, g_h, g_w);
    reference(g_c, g_h, g_w);
    int oh = (g_h + 1) / 2, ow = (g_w + 1) / 2;
    uint32_t cs = 0;
    for (int c = 0; c < g_c; c++)
        for (int oy = 0; oy < oh; oy++)
            for (int ox = 0; ox < ow; ox++) {
                if (out[c][oy][ox] != ref[c][oy][ox])
                    return 23;
                cs = cs * 31u + (uint32_t)(int32_t)out[c][oy][ox];
            }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
