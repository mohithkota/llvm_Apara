/* Threshold a uint8 image at its integer mean, then remove foreground regions that touch the image
   border (4-connected flood fill with an explicit queue array); image size from globals.
   Checked by repeated forward/backward propagation sweeps of a border-reachability mark. */
#include <stdint.h>

#define MAXW 40
#define MAXH 34

uint8_t g_img[MAXH * MAXW];
uint8_t g_out[MAXH * MAXW];
int16_t g_q[MAXH * MAXW];
uint8_t g_mark[MAXH * MAXW];
int32_t g_thr;
int32_t g_kept;
int g_w;
int g_h;
int32_t g_checksum;

static void init(void)
{
    for (int y = 0; y < g_h; y++)
        for (int x = 0; x < g_w; x++) {
            int v = ((x / 6 + y / 5) % 2) * 120 + (x * 7 + y * 3) % 50;
            if (x % 11 == 5 || y % 9 == 4)
                v = 20; /* dark grid lines split the blobs */
            g_img[y * g_w + x] = (uint8_t)v;
        }
}

static void compute(void)
{
    int w = g_w, h = g_h, n = w * h;
    int32_t s = 0;
    for (int i = 0; i < n; i++)
        s += g_img[i];
    g_thr = s / n;
    for (int i = 0; i < n; i++)
        g_out[i] = (uint8_t)(g_img[i] > g_thr);
    int head = 0, tail = 0;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            if (y != 0 && y != h - 1 && x != 0 && x != w - 1)
                continue;
            int i = y * w + x;
            if (g_out[i]) {
                g_out[i] = 0;
                g_q[tail++] = (int16_t)i;
            }
        }
    while (head < tail) {
        int i = g_q[head++];
        int x = i % w, y = i / w;
        if (x > 0 && g_out[i - 1]) {
            g_out[i - 1] = 0;
            g_q[tail++] = (int16_t)(i - 1);
        }
        if (x < w - 1 && g_out[i + 1]) {
            g_out[i + 1] = 0;
            g_q[tail++] = (int16_t)(i + 1);
        }
        if (y > 0 && g_out[i - w]) {
            g_out[i - w] = 0;
            g_q[tail++] = (int16_t)(i - w);
        }
        if (y < h - 1 && g_out[i + w]) {
            g_out[i + w] = 0;
            g_q[tail++] = (int16_t)(i + w);
        }
    }
    int kept = 0;
    for (int i = 0; i < n; i++)
        kept += g_out[i];
    g_kept = kept;
}

static int fg(int y, int x)
{
    return g_img[y * g_w + x] > g_thr;
}

static int check(void)
{
    int w = g_w, h = g_h;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            int border = y == 0 || x == 0 || y == h - 1 || x == w - 1;
            g_mark[y * w + x] = (uint8_t)(border && fg(y, x));
        }
    int changed = 1;
    while (changed) {
        changed = 0;
        for (int y = 1; y < h - 1; y++)
            for (int x = 1; x < w - 1; x++) {
                uint8_t *m = &g_mark[y * w + x];
                if (!*m && fg(y, x) && (m[-1] || m[-w] || m[1] || m[w])) {
                    *m = 1;
                    changed = 1;
                }
            }
        for (int y = h - 2; y >= 1; y--)
            for (int x = w - 2; x >= 1; x--) {
                uint8_t *m = &g_mark[y * w + x];
                if (!*m && fg(y, x) && (m[1] || m[w] || m[-1] || m[-w])) {
                    *m = 1;
                    changed = 1;
                }
            }
    }
    int kept = 0;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            int want = fg(y, x) && !g_mark[y * w + x];
            if (want != g_out[y * w + x])
                return 1;
            kept += want;
        }
    return kept == g_kept ? 0 : 2;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_w = 37;
    g_h = 31;
    init();
    compute();
    int32_t cs = g_thr * 10000 + g_kept;
    for (int i = 0; i < g_w * g_h; i++)
        cs += g_out[i] * (i % 31);
    g_checksum = cs;
        /* KERNEL END */
return check();
}
