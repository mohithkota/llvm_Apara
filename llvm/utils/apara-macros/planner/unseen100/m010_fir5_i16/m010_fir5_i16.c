/* 5-tap int16 FIR filter y[n] = sum_k h[k] * x[n + 4 - k] over the valid region (200 outputs).
   Reference accumulates tap by tap over the whole output (tap-outer order). */
#include <stdint.h>

#define TAPS 5
#define NOUT 200
#define NIN (NOUT + TAPS - 1)

int16_t x[NIN];
int16_t h[TAPS];
int32_t y[NOUT];
int32_t yr[NOUT];
int32_t g_checksum;

static void init(void)
{
    for (int n = 0; n < NIN; n++)
        x[n] = (int16_t)((n * 389 + 77) % 8001 - 4000);
    h[0] = 3;
    h[1] = -12;
    h[2] = 41;
    h[3] = -12;
    h[4] = 3;
}

static void fir(void)
{
    for (int n = 0; n < NOUT; n++) {
        int32_t acc = 0;
        for (int k = 0; k < TAPS; k++)
            acc += h[k] * x[n + TAPS - 1 - k];
        y[n] = acc;
    }
}

static void reference(void)
{
    for (int n = 0; n < NOUT; n++)
        yr[n] = 0;
    for (int k = TAPS - 1; k >= 0; k--) {
        int32_t c = h[k];
        const int16_t *src = &x[TAPS - 1 - k];
        for (int n = 0; n < NOUT; n++)
            yr[n] += c * src[n];
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    fir();
    reference();
    uint32_t cs = 0;
    for (int n = 0; n < NOUT; n++) {
        if (y[n] != yr[n])
            return 12;
        cs = cs * 31u + (uint32_t)y[n];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
