/* SGD with momentum on int16 weights over several steps: grad depends on the current weight,
   v = v*7/8 + grad, w = sat16(w - v/16). Weight count and step count from globals. */
#include <stdint.h>

#define MAXN 512

int g_n;
int g_steps;
int16_t W[MAXN];
int32_t Vel[MAXN];
int16_t WR[MAXN];
int32_t VelR[MAXN];
int32_t g_checksum;

static int16_t sat16(int32_t v)
{
    return (int16_t)(v > 32767 ? 32767 : (v < -32768 ? -32768 : v));
}

static void reference(void)
{
    for (int i = 0; i < g_n; i++) {
        int32_t w = WR[i], v = VelR[i];
        int t = 0;
        while (t != g_steps) {
            int32_t g = (w * 5) / 4 + ((i + t) % 11) * 40 - 200;
            v = (v * 7) / 8 + g;
            int32_t nw = w - v / 16;
            if (nw > INT16_MAX) nw = INT16_MAX;
            else if (nw < INT16_MIN) nw = INT16_MIN;
            w = nw;
            t++;
        }
        WR[i] = (int16_t)w;
        VelR[i] = v;
    }
}

int main(void)
{
    g_n = 300;
    g_steps = 7;
    for (int i = 0; i < MAXN; i++) {
        W[i] = (int16_t)((i * 997 + 123) % 30001 - 15000);
        Vel[i] = (i * 31) % 201 - 100;
        WR[i] = W[i];
        VelR[i] = Vel[i];
    }
    /* KERNEL BEGIN */
    {
    /* B4: x % 11 = x - 11 * ((x * 2979) >> 15), exact for 0 <= x < 2^15/... checked: exact for 0 <= x <= 1199 */
    if (g_n >= 0 && g_steps >= 0 && g_n + g_steps <= 1199) {
    for (int t = 0; t < g_steps; t++) {
        int i = 0;
        for (; i + 3 < g_n; i += 4) {
            { int x = i + 0 + t; int m = x - 11 * ((x * 2979) >> 15);
              int32_t w0 = W[i + 0], v0 = Vel[i + 0];
                { int32_t g = (w0 * 5) / 4 + (m) * 40 - 200;
                  v0 = v0 * 7 / 8 + g;
                  int32_t nw = w0 - v0 / 16; w0 = nw > 32767 ? 32767 : (nw < -32768 ? -32768 : nw); }
              Vel[i + 0] = v0; W[i + 0] = (int16_t)w0; }
            { int x = i + 1 + t; int m = x - 11 * ((x * 2979) >> 15);
              int32_t w1 = W[i + 1], v1 = Vel[i + 1];
                { int32_t g = (w1 * 5) / 4 + (m) * 40 - 200;
                  v1 = v1 * 7 / 8 + g;
                  int32_t nw = w1 - v1 / 16; w1 = nw > 32767 ? 32767 : (nw < -32768 ? -32768 : nw); }
              Vel[i + 1] = v1; W[i + 1] = (int16_t)w1; }
            { int x = i + 2 + t; int m = x - 11 * ((x * 2979) >> 15);
              int32_t w2 = W[i + 2], v2 = Vel[i + 2];
                { int32_t g = (w2 * 5) / 4 + (m) * 40 - 200;
                  v2 = v2 * 7 / 8 + g;
                  int32_t nw = w2 - v2 / 16; w2 = nw > 32767 ? 32767 : (nw < -32768 ? -32768 : nw); }
              Vel[i + 2] = v2; W[i + 2] = (int16_t)w2; }
            { int x = i + 3 + t; int m = x - 11 * ((x * 2979) >> 15);
              int32_t w3 = W[i + 3], v3 = Vel[i + 3];
                { int32_t g = (w3 * 5) / 4 + (m) * 40 - 200;
                  v3 = v3 * 7 / 8 + g;
                  int32_t nw = w3 - v3 / 16; w3 = nw > 32767 ? 32767 : (nw < -32768 ? -32768 : nw); }
              Vel[i + 3] = v3; W[i + 3] = (int16_t)w3; }
        }
        for (; i < g_n; i++) {
            int32_t g = ((int32_t)W[i] * 5) / 4 + ((i + t) % 11) * 40 - 200;
            Vel[i] = Vel[i] * 7 / 8 + g;
            int32_t nw = (int32_t)W[i] - Vel[i] / 16; W[i] = (int16_t)(nw > 32767 ? 32767 : (nw < -32768 ? -32768 : nw));
        }
    }
    } else {
    for (int t = 0; t < g_steps; t++)
        for (int i = 0; i < g_n; i++) {
            int32_t g = ((int32_t)W[i] * 5) / 4 + ((i + t) % 11) * 40 - 200;
            Vel[i] = Vel[i] * 7 / 8 + g;
            int32_t nw = (int32_t)W[i] - Vel[i] / 16; W[i] = (int16_t)(nw > 32767 ? 32767 : (nw < -32768 ? -32768 : nw));
        }
    }
    }
    /* KERNEL END */
    reference();
    uint32_t cs = 0;
    for (int i = 0; i < g_n; i++) {
        if (W[i] != WR[i]) return 1;
        if (Vel[i] != VelR[i]) return 2;
        cs = cs * 31u + (uint32_t)(uint16_t)W[i];
        cs = cs * 31u + (uint32_t)Vel[i];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    return 0;
}
