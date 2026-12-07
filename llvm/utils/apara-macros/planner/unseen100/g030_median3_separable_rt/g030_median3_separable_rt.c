/* Separable median filter on a uint8 image: horizontal median-of-3 then vertical median-of-3,
   with replicated (clamped) borders; image size from globals. Min/max median formula checked
   against an on-the-fly per-pixel version that sorts triples with swaps. */
#include <stdint.h>

#define MAXW 40
#define MAXH 32

uint8_t g_img[MAXH * MAXW];
uint8_t g_tmp[MAXH * MAXW];
uint8_t g_out[MAXH * MAXW];
uint8_t g_ref[MAXH * MAXW];
int g_w;
int g_h;
int32_t g_checksum;

static void init(void)
{
    for (int y = 0; y < g_h; y++)
        for (int x = 0; x < g_w; x++) {
            int v = (x * 37 + y * 11) % 64 + 96;
            if ((x * 7 + y * 13) % 17 == 0)
                v = 255; /* salt */
            if ((x * 5 + y * 3) % 19 == 0)
                v = 0; /* pepper */
            g_img[y * g_w + x] = (uint8_t)v;
        }
}

static int imin(int a, int b) { return a < b ? a : b; }
static int imax(int a, int b) { return a > b ? a : b; }

static int med3(int a, int b, int c)
{
    return imax(imin(a, b), imin(imax(a, b), c));
}

static void compute(void)
{
    int w = g_w, h = g_h;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            int xl = x > 0 ? x - 1 : 0;
            int xr = x < w - 1 ? x + 1 : w - 1;
            g_tmp[y * w + x] = (uint8_t)med3(g_img[y * w + xl], g_img[y * w + x], g_img[y * w + xr]);
        }
    for (int y = 0; y < h; y++) {
        int yu = y > 0 ? y - 1 : 0;
        int yd = y < h - 1 ? y + 1 : h - 1;
        for (int x = 0; x < w; x++)
            g_out[y * w + x] = (uint8_t)med3(g_tmp[yu * w + x], g_tmp[y * w + x], g_tmp[yd * w + x]);
    }
}

static int sort3_mid(int a, int b, int c)
{
    int t;
    if (a > b) { t = a; a = b; b = t; }
    if (b > c) { t = b; b = c; c = t; }
    if (a > b) { t = a; a = b; b = t; }
    return b;
}

static int hmed(int y, int x)
{
    int c = g_img[y * g_w + x];
    int l = c, r = c;
    if (x > 0)
        l = g_img[y * g_w + x - 1];
    if (x + 1 < g_w)
        r = g_img[y * g_w + x + 1];
    return sort3_mid(l, c, r);
}

static int check(void)
{
    int x = 0;
    while (x < g_w) {
        int y = 0;
        while (y < g_h) {
            int m = hmed(y, x);
            int u = y == 0 ? m : hmed(y - 1, x);
            int d = y == g_h - 1 ? m : hmed(y + 1, x);
            g_ref[y * g_w + x] = (uint8_t)sort3_mid(u, m, d);
            y++;
        }
        x++;
    }
    for (int i = 0; i < g_w * g_h; i++)
        if (g_ref[i] != g_out[i])
            return 1 + i % 100;
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_w = 35;
    g_h = 29;
    init();
    compute();
    int32_t cs = 0;
    for (int i = 0; i < g_w * g_h; i++)
        cs += g_out[i] ^ (i & 0xFF);
    g_checksum = cs;
        /* KERNEL END */
return check();
}
