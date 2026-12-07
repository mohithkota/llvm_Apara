/* 3x3 max pooling with stride 2 and padding 1 (padding ignored) on CHW int16 data, followed by global
   average pooling per channel. Sizes set at run time; reference recomputes each window from clipped ranges. */
#include <stdint.h>

#define MAXC 16
#define MAXH 17
#define MAXW 17
#define MAXOH ((MAXH + 1) / 2)
#define MAXOW ((MAXW + 1) / 2)

int g_c, g_h, g_w;
int16_t in[MAXC][MAXH][MAXW];
int16_t pooled[MAXC][MAXOH][MAXOW];
int32_t gap[MAXC];
int32_t g_checksum;

static void init(void)
{
    for (int c = 0; c < g_c; c++)
        for (int y = 0; y < g_h; y++)
            for (int x = 0; x < g_w; x++)
                in[c][y][x] = (int16_t)((c * 1009 + y * 313 + x * 157 + y * x * 11) % 20001 - 10000);
}

static void pool(int nc, int h, int w)
{
    int oh = (h + 1) / 2, ow = (w + 1) / 2;
    for (int c = 0; c < nc; c++) {
        int32_t sum = 0;
        for (int oy = 0; oy < oh; oy++)
            for (int ox = 0; ox < ow; ox++) {
                int16_t m = INT16_MIN;
                for (int ky = 0; ky < 3; ky++) {
                    int iy = 2 * oy - 1 + ky;
                    if (iy < 0 || iy >= h)
                        continue;
                    for (int kx = 0; kx < 3; kx++) {
                        int ix = 2 * ox - 1 + kx;
                        if (ix >= 0 && ix < w && in[c][iy][ix] > m)
                            m = in[c][iy][ix];
                    }
                }
                pooled[c][oy][ox] = m;
                sum += m;
            }
        gap[c] = sum / (oh * ow);
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_c = 16;
    g_h = 17;
    g_w = 17;
    init();
    pool(g_c, g_h, g_w);

    int oh = (g_h + 1) / 2, ow = (g_w + 1) / 2;
    uint32_t cs = 0;
    for (int c = 0; c < g_c; c++) {
        int32_t total = 0;
        for (int oy = 0; oy < oh; oy++) {
            int ylo = oy * 2 - 1 < 0 ? 0 : oy * 2 - 1;
            int yhi = oy * 2 + 1 > g_h - 1 ? g_h - 1 : oy * 2 + 1;
            for (int ox = 0; ox < ow; ox++) {
                int xlo = ox * 2 - 1 < 0 ? 0 : ox * 2 - 1;
                int xhi = ox * 2 + 1 > g_w - 1 ? g_w - 1 : ox * 2 + 1;
                int32_t m = in[c][ylo][xlo];
                for (int iy = ylo; iy <= yhi; iy++)
                    for (int ix = xlo; ix <= xhi; ix++)
                        m = in[c][iy][ix] > m ? in[c][iy][ix] : m;
                if (m != pooled[c][oy][ox])
                    return 26;
                total += m;
            }
        }
        int32_t avg = total / (oh * ow);
        if (avg != gap[c])
            return 27;
        cs = cs * 31u + (uint32_t)avg;
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
