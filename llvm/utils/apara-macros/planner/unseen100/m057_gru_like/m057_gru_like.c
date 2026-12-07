/* GRU-like recurrent cell over 9 steps, integer Q8: update gate z and reset gate r via a hard
   sigmoid (0..256), candidate c = hard-tanh of input part + (r*h)/256 recurrent part,
   h = ((256 - z) * h + z * c) / 256. */
#include <stdint.h>

#define T 9
#define H 10
#define IN 5

int8_t Xs[T][IN];
int8_t Wz[H][IN + H], Wr[H][IN + H], Wc[H][IN + H];
int16_t Hst[H];
int16_t HstR[H];
int16_t Trace[T][H];
int32_t g_checksum;

static int32_t hsig(int32_t v)  /* hard sigmoid: 128 + v/4 clamped to [0,256] */
{
    int32_t s = 128 + v / 4;
    return s < 0 ? 0 : (s > 256 ? 256 : s);
}

static int32_t htanh(int32_t v)
{
    return v < -256 ? -256 : (v > 256 ? 256 : v);
}

static void gru(void)
{
    for (int j = 0; j < H; j++) Hst[j] = 0;
    for (int t = 0; t < T; t++) {
        int32_t z[H], r[H], hn[H];
        for (int j = 0; j < H; j++) {
            int32_t az = 0, ar = 0;
            for (int k = 0; k < IN; k++) {
                az += Wz[j][k] * Xs[t][k];
                ar += Wr[j][k] * Xs[t][k];
            }
            for (int k = 0; k < H; k++) {
                az += Wz[j][IN + k] * Hst[k] / 4;
                ar += Wr[j][IN + k] * Hst[k] / 4;
            }
            z[j] = hsig(az / 16);
            r[j] = hsig(ar / 16);
        }
        for (int j = 0; j < H; j++) {
            int32_t ac = 0;
            for (int k = 0; k < IN; k++)
                ac += Wc[j][k] * Xs[t][k];
            for (int k = 0; k < H; k++)
                ac += Wc[j][IN + k] * (r[k] * Hst[k] / 256) / 4;
            int32_t c = htanh(ac / 16);
            hn[j] = ((256 - z[j]) * Hst[j] + z[j] * c) / 256;
        }
        for (int j = 0; j < H; j++) {
            Hst[j] = (int16_t)hn[j];
            Trace[t][j] = Hst[j];
        }
    }
}

static int reference(void)
{
    int32_t h[H];
    for (int j = 0; j < H; j++) h[j] = 0;
    int t = 0;
    while (t < T) {
        int32_t rh[H], zz[H], nh[H];
        /* reset gate first, for all units, and the reset-scaled state */
        for (int j = H - 1; j >= 0; j--) {
            int32_t a = 0;
            for (int k = 0; k < IN + H; k++)
                a += k < IN ? Wr[j][k] * Xs[t][k] : Wr[j][k] * h[k - IN] / 4;
            int32_t g = 128 + (a / 16) / 4;
            g = g > 256 ? 256 : g;
            g = g < 0 ? 0 : g;
            rh[j] = g * h[j] / 256;
        }
        for (int j = 0; j < H; j++) {
            int32_t a = 0, b = 0;
            for (int k = 0; k < IN + H; k++) {
                if (k < IN) {
                    a += Wz[j][k] * Xs[t][k];
                    b += Wc[j][k] * Xs[t][k];
                } else {
                    a += Wz[j][k] * h[k - IN] / 4;
                    b += Wc[j][k] * rh[k - IN] / 4;
                }
            }
            int32_t g = 128 + (a / 16) / 4;
            zz[j] = g > 256 ? 256 : (g < 0 ? 0 : g);
            int32_t c = b / 16;
            if (c > 256) c = 256;
            if (c < -256) c = -256;
            nh[j] = (zz[j] * c + (256 - zz[j]) * h[j]) / 256;
        }
        for (int j = 0; j < H; j++) {
            h[j] = nh[j];
            if (h[j] != Trace[t][j]) return 2;
        }
        t++;
    }
    for (int j = 0; j < H; j++) HstR[j] = (int16_t)h[j];
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    for (int t = 0; t < T; t++)
        for (int k = 0; k < IN; k++)
            Xs[t][k] = (int8_t)((t * 53 + k * 37 + 1) % 255 - 127);
    for (int j = 0; j < H; j++)
        for (int k = 0; k < IN + H; k++) {
            Wz[j][k] = (int8_t)((j * 17 + k * 11 + 3) % 51 - 25);
            Wr[j][k] = (int8_t)((j * 7 + k * 29 + 5) % 47 - 23);
            Wc[j][k] = (int8_t)((j * 31 + k * 19 + 2) % 63 - 31);
        }
    gru();
    int rc = reference();
    if (rc) return rc;
    uint32_t cs = 0;
    for (int j = 0; j < H; j++) {
        if (Hst[j] != HstR[j]) return 1;
        cs = cs * 31u + (uint32_t)(uint16_t)Hst[j];
    }
    for (int t = 0; t < T; t++)
        for (int j = 0; j < H; j++)
            cs = cs * 31u + (uint32_t)(uint16_t)Trace[t][j];
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
