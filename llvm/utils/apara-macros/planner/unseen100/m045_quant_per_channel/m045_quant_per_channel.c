/* Symmetric per-channel quantisation of int32 activations to int8: scale = absmax/127 + 1,
   q = round-half-away(x / scale) saturated to [-127,127]; then dequantise and sum the
   absolute quantisation error per channel. */
#include <stdint.h>

#define C 8
#define N 60

int32_t X[C][N];
int8_t Qv[C][N];
int8_t QvR[C][N];
int32_t ScaleC[C];
int32_t ErrC[C];
int32_t ErrCR[C];
int32_t g_checksum;

static void quantise(void)
{
    for (int c = 0; c < C; c++) {
        int32_t amax = 0;
        for (int n = 0; n < N; n++) {
            int32_t a = X[c][n] < 0 ? -X[c][n] : X[c][n];
            if (a > amax) amax = a;
        }
        int32_t s = amax / 127 + 1;
        ScaleC[c] = s;
        int32_t err = 0;
        for (int n = 0; n < N; n++) {
            int32_t x = X[c][n];
            int32_t q = (x + (x >= 0 ? s / 2 : -(s / 2))) / s;
            if (q > 127) q = 127;
            if (q < -127) q = -127;
            Qv[c][n] = (int8_t)q;
            int32_t e = x - q * s;
            err += e < 0 ? -e : e;
        }
        ErrC[c] = err;
    }
}

static int reference(void)
{
    for (int c = C - 1; c >= 0; c--) {
        int32_t mx = 0, mn = 0;
        int n = 0;
        while (n < N) {
            if (X[c][n] > mx) mx = X[c][n];
            if (X[c][n] < mn) mn = X[c][n];
            n++;
        }
        int32_t amax = mx > -mn ? mx : -mn;
        int32_t s = 1 + amax / 127;
        if (s != ScaleC[c]) return 3;
        int32_t err = 0;
        for (n = N - 1; n >= 0; n--) {
            int32_t x = X[c][n];
            int32_t mag = x < 0 ? -x : x;
            int32_t qm = (mag + s / 2) / s;
            if (qm > 127) qm = 127;
            int32_t q = x < 0 ? -qm : qm;
            QvR[c][n] = (int8_t)q;
            int32_t deq = q * s;
            err += deq > x ? deq - x : x - deq;
        }
        ErrCR[c] = err;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    for (int c = 0; c < C; c++)
        for (int n = 0; n < N; n++)
            X[c][n] = ((c * 7919 + n * 104729 + 13) % 20001 - 10000) * (c + 1);
    quantise();
    int rc = reference();
    if (rc) return rc;
    uint32_t cs = 0;
    for (int c = 0; c < C; c++) {
        if (ErrC[c] != ErrCR[c]) return 2;
        cs = cs * 31u + (uint32_t)ErrC[c];
        for (int n = 0; n < N; n++) {
            if (Qv[c][n] != QvR[c][n]) return 1;
            cs = cs * 31u + (uint32_t)(uint8_t)Qv[c][n];
        }
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
