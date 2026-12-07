/* Asymmetric (affine) uint8 quantisation of an int16 tensor: find min/max (range forced to
   include 0), scale = ceil((max-min)/255), zero point = round(-min/scale), q = clamp(round(x/scale)+zp),
   then dequantise and measure the maximum absolute error. Length from a global. */
#include <stdint.h>

#define MAXN 512

int g_n;
int16_t X[MAXN];
uint8_t Q[MAXN];
uint8_t QR[MAXN];
int32_t Deq[MAXN];
int32_t Scale, Zp, MaxErr;
int32_t g_checksum;

static int32_t rdiv(int32_t a, int32_t b) /* b > 0, round half away from zero */
{
    return a >= 0 ? (a + b / 2) / b : -((-a + b / 2) / b);
}

static void quant(void)
{
    int32_t mn = 0, mx = 0;
    for (int i = 0; i < g_n; i++) {
        if (X[i] < mn) mn = X[i];
        if (X[i] > mx) mx = X[i];
    }
    Scale = (mx - mn + 254) / 255;
    if (Scale == 0) Scale = 1;
    Zp = rdiv(-mn, Scale);
    MaxErr = 0;
    for (int i = 0; i < g_n; i++) {
        int32_t q = rdiv(X[i], Scale) + Zp;
        if (q < 0) q = 0;
        if (q > 255) q = 255;
        Q[i] = (uint8_t)q;
        Deq[i] = (q - Zp) * Scale;
        int32_t e = Deq[i] - X[i];
        if (e < 0) e = -e;
        if (e > MaxErr) MaxErr = e;
    }
}

static int reference(void)
{
    int32_t mn = X[g_n - 1], mx = X[g_n - 1];
    for (int i = g_n - 2; i >= 0; i--) {
        mn = X[i] < mn ? X[i] : mn;
        mx = X[i] > mx ? X[i] : mx;
    }
    if (mn > 0) mn = 0;
    if (mx < 0) mx = 0;
    int32_t range = mx - mn;
    int32_t s = range / 255 + (range % 255 != 0);
    if (s < 1) s = 1;
    if (s != Scale) return 3;
    int32_t zp = (-mn * 2 + s) / (2 * s);
    if (zp != Zp) return 4;
    int32_t me = 0;
    int i = 0;
    while (i < g_n) {
        int32_t x = X[i];
        int32_t ax = x < 0 ? -x : x;
        int32_t qa = (2 * ax + s) / (2 * s);
        int32_t q = (x < 0 ? -qa : qa) + zp;
        q = q > 255 ? 255 : q;
        q = q < 0 ? 0 : q;
        QR[i] = (uint8_t)q;
        int32_t d = (q - zp) * s;
        int32_t e = d > x ? d - x : x - d;
        if (e > me) me = e;
        i++;
    }
    if (me != MaxErr) return 5;
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 333;
    for (int i = 0; i < MAXN; i++)
        X[i] = (int16_t)((i * 211 + 97) % 3001 - 1100);
    quant();
    int rc = reference();
    if (rc) return rc;
    uint32_t cs = 0;
    for (int i = 0; i < g_n; i++) {
        if (Q[i] != QR[i]) return 1;
        cs = cs * 31u + Q[i];
    }
    cs = cs * 31u + (uint32_t)(Scale * 256 + Zp);
    cs = cs * 31u + (uint32_t)MaxErr;
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
