/* Inclusive prefix sums of int16 samples and range-sum queries answered by prefix differences
   (sizes from globals). Checked against suffix sums (total minus suffix) and direct range loops. */
#include <stdint.h>

#define MAXN 1600
#define MAXQ 200

int16_t g_x[MAXN];
int32_t g_pre[MAXN];
int32_t g_suf[MAXN + 1];
int16_t g_ql[MAXQ];
int16_t g_qr[MAXQ];
int32_t g_qs[MAXQ];
int g_n;
int g_q;
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < g_n; i++)
        g_x[i] = (int16_t)((i * 1103 + 12345) % 4001 - 2000);
    for (int k = 0; k < g_q; k++) {
        int l = (k * 97 + 31) % g_n;
        int len = 1 + (k * 13 + 7) % 90;
        int r = l + len - 1;
        if (r >= g_n)
            r = g_n - 1;
        g_ql[k] = (int16_t)l;
        g_qr[k] = (int16_t)r;
    }
}

static void compute(void)
{
    int32_t s = 0;
    for (int i = 0; i < g_n; i++) {
        s += g_x[i];
        g_pre[i] = s;
    }
    for (int k = 0; k < g_q; k++) {
        int l = g_ql[k], r = g_qr[k];
        g_qs[k] = g_pre[r] - (l > 0 ? g_pre[l - 1] : 0);
    }
}

static int check(void)
{
    g_suf[g_n] = 0;
    int i = g_n;
    while (i > 0) {
        i--;
        g_suf[i] = g_suf[i + 1] + g_x[i];
    }
    int32_t total = g_suf[0];
    for (i = 0; i < g_n; i++)
        if (g_pre[i] != total - g_suf[i + 1])
            return 1;
    for (int k = 0; k < g_q; k++) {
        int32_t s = 0;
        int j = g_qr[k];
        while (j >= g_ql[k]) {
            s += g_x[j];
            j--;
        }
        if (s != g_qs[k])
            return 2;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 1500;
    g_q = 187;
    init();
    compute();
    int32_t cs = 0;
    for (int i = 0; i < g_n; i += 3)
        cs += g_pre[i];
    for (int k = 0; k < g_q; k++)
        cs ^= g_qs[k];
    g_checksum = cs;
        /* KERNEL END */
return check();
}
