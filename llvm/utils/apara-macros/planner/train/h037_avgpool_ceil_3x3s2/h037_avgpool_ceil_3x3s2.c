/* 3x3 stride-2 average pooling in ceil mode (windows clipped at the border, divide by valid count); uint8 image, size from inputs. */
#include <stdint.h>
#define MAXD 13
#define MAXO 7
uint8_t g_in[MAXD][MAXD];
int32_t g_height;
int32_t g_width;
uint8_t g_out[MAXO][MAXO];
int32_t g_checksum;
int main(void)
{
    int h = g_height, w = g_width;
    if (h > MAXD) h = MAXD;
    if (w > MAXD) w = MAXD;
    if (h < 3) h = 3;
    if (w < 3) w = 3;
    int oh = (h - 3 + 1) / 2 + 1, ow = (w - 3 + 1) / 2 + 1;
    if ((oh - 1) * 2 >= h) oh--;
    if ((ow - 1) * 2 >= w) ow--;
    /* KERNEL BEGIN */
    for (int oy = 0; oy < oh; oy++)
        for (int ox = 0; ox < ow; ox++) {
            int y0 = oy * 2, x0 = ox * 2;
            int y1 = y0 + 3 > h ? h : y0 + 3;
            int x1 = x0 + 3 > w ? w : x0 + 3;
            uint32_t sum = 0;
            for (int y = y0; y < y1; y++)
                for (int x = x0; x < x1; x++) sum += g_in[y][x];
            uint32_t cnt = (uint32_t)((y1 - y0) * (x1 - x0));
            g_out[oy][ox] = (uint8_t)((sum + cnt / 2) / cnt);
        }
    /* KERNEL END */
    uint32_t cs = 0;
    for (int oy = 0; oy < oh; oy++)
        for (int ox = 0; ox < ow; ox++) cs = cs * 31u + g_out[oy][ox];
    g_checksum = (int32_t)cs;
    uint32_t ii[MAXD + 1][MAXD + 1];
    for (int x = 0; x <= w; x++) ii[0][x] = 0;
    for (int y = 1; y <= h; y++) {
        uint32_t row = 0;
        ii[y][0] = 0;
        for (int x = 1; x <= w; x++) { row += g_in[y - 1][x - 1]; ii[y][x] = ii[y - 1][x] + row; }
    }
    int bad = 0;
    for (int oy = 0; oy < oh; oy++)
        for (int ox = 0; ox < ow; ox++) {
            int y0 = oy * 2, x0 = ox * 2;
            int y1 = y0 + 3, x1 = x0 + 3;
            if (y1 > h) y1 = h;
            if (x1 > w) x1 = w;
            uint32_t s = ii[y1][x1] - ii[y0][x1] - ii[y1][x0] + ii[y0][x0];
            uint32_t n = (uint32_t)((y1 - y0) * (x1 - x0));
            if ((uint8_t)((s * 2 + n) / (2 * n)) != g_out[oy][ox]) bad = 1 + ((oy * MAXO + ox) % 100);
        }
    return bad;
}
