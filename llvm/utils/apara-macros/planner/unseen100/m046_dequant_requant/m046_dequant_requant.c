/* Requantisation between layers: int8 input with per-channel zero point zp_in, Q15 multiplier M,
   r = zp_out + round((q - zp_in) * M / 32768) saturated to uint8. Pixel and channel counts
   from globals. */
#include <stdint.h>

#define MAXP 96
#define MAXC 8

int g_p, g_c;
int8_t Qin[MAXP][MAXC];
int8_t ZpIn[MAXC];
int32_t Mult[MAXC];
uint8_t ZpOut;
uint8_t Out[MAXP][MAXC];
uint8_t OutR[MAXP][MAXC];
int32_t g_checksum;

static int32_t round_q15(int32_t v)
{
    return v >= 0 ? (v + 16384) / 32768 : -((-v + 16384) / 32768);
}

static void requant(void)
{
    for (int p = 0; p < g_p; p++)
        for (int c = 0; c < g_c; c++) {
            int32_t v = ((int32_t)Qin[p][c] - ZpIn[c]) * Mult[c];
            int32_t r = (int32_t)ZpOut + round_q15(v);
            if (r < 0) r = 0;
            if (r > 255) r = 255;
            Out[p][c] = (uint8_t)r;
        }
}

static void reference(void)
{
    int c = 0;
    while (c < g_c) {
        int32_t zp = ZpIn[c], m = Mult[c];
        for (int p = g_p - 1; p >= 0; p--) {
            int32_t d = Qin[p][c] - zp;
            int32_t r;
            if (d < 0) {
                uint32_t mag = (uint32_t)(-d) * (uint32_t)m;
                r = ZpOut - (int32_t)((mag + 16384u) >> 15);
            } else {
                uint32_t mag = (uint32_t)d * (uint32_t)m;
                r = ZpOut + (int32_t)((mag + 16384u) >> 15);
            }
            OutR[p][c] = (uint8_t)(r > 255 ? 255 : (r < 0 ? 0 : r));
        }
        c++;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_p = 81;
    g_c = 5;
    ZpOut = 128;
    for (int c = 0; c < MAXC; c++) {
        ZpIn[c] = (int8_t)((c * 13) % 21 - 10);
        Mult[c] = 9000 + c * 3100;
    }
    for (int p = 0; p < MAXP; p++)
        for (int c = 0; c < MAXC; c++)
            Qin[p][c] = (int8_t)((p * 67 + c * 101 + 29) % 256 - 128);
    requant();
    reference();
    uint32_t cs = 0;
    for (int p = 0; p < g_p; p++)
        for (int c = 0; c < g_c; c++) {
            if (Out[p][c] != OutR[p][c]) return 1;
            cs = cs * 31u + Out[p][c];
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
