/* Saturating narrowing of int32 accumulators: rounding right-shift by 6 (on magnitudes),
   saturate to int16, and a second narrowing to int8 by 1/256 with saturation; count the
   saturated elements at each stage. */
#include <stdint.h>
#include <limits.h>

#define N 700

int32_t Acc[N];
int16_t H[N];
int8_t B8[N];
int16_t HR[N];
int8_t B8R[N];
int32_t Sat16, Sat8;
int32_t g_checksum;

static void narrow(void)
{
    Sat16 = 0; Sat8 = 0;
    for (int i = 0; i < N; i++) {
        int32_t a = Acc[i];
        int32_t r = a >= 0 ? (a + 32) / 64 : -((-a + 32) / 64);
        if (r > 32767) { r = 32767; Sat16++; }
        else if (r < -32768) { r = -32768; Sat16++; }
        H[i] = (int16_t)r;
        int32_t b = r / 256;
        if (b > 127) { b = 127; Sat8++; }
        else if (b < -128) { b = -128; Sat8++; }
        B8[i] = (int8_t)b;
    }
}

static int reference(void)
{
    int32_t s16 = 0, s8 = 0;
    int i = N;
    while (i--) {
        int32_t a = Acc[i];
        int neg = a < 0;
        uint32_t mag = neg ? (uint32_t)0 - (uint32_t)a : (uint32_t)a;
        uint32_t m = (mag + 32u) >> 6;
        int32_t r;
        if (!neg) {
            r = m > (uint32_t)SHRT_MAX ? SHRT_MAX : (int32_t)m;
            if (m > (uint32_t)SHRT_MAX) s16++;
        } else {
            r = m > 32768u ? SHRT_MIN : -(int32_t)m;
            if (m > 32768u) s16++;
        }
        HR[i] = (int16_t)r;
        int32_t b = r / 256;
        int32_t bc = b < SCHAR_MIN ? SCHAR_MIN : (b > SCHAR_MAX ? SCHAR_MAX : b);
        if (bc != b) s8++;
        B8R[i] = (int8_t)bc;
    }
    if (s16 != Sat16) return 3;
    if (s8 != Sat8) return 4;
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    for (int i = 0; i < N; i++)
        Acc[i] = ((i * 7907 + 1237) % 9001 - 4500) * ((i % 9) * 120 + 7);
    narrow();
    int rc = reference();
    if (rc) return rc;
    uint32_t cs = 0;
    for (int i = 0; i < N; i++) {
        if (H[i] != HR[i]) return 1;
        if (B8[i] != B8R[i]) return 2;
        cs = cs * 31u + (uint32_t)(uint16_t)H[i];
        cs = cs * 31u + (uint32_t)(uint8_t)B8[i];
    }
    cs = cs * 31u + (uint32_t)Sat16 * 1000u + (uint32_t)Sat8;
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
