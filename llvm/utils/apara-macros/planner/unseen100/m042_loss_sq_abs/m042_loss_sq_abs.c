/* Batch loss computations on int16 predictions and targets: per-sample squared error, absolute
   error and Huber loss (delta 64), plus batch totals and the mean squared error.
   Batch size and output width from globals. */
#include <stdint.h>

#define MAXB 32
#define MAXK 16
#define DELTA 64

int g_batch, g_k;
int16_t Pred[MAXB][MAXK];
int16_t Tgt[MAXB][MAXK];
int32_t SqE[MAXB], AbsE[MAXB], Hub[MAXB];
int32_t SqER[MAXB], AbsER[MAXB], HubR[MAXB];
int32_t TotSq, TotAbs, TotHub, MeanSq;
int32_t g_checksum;

static void losses(void)
{
    TotSq = 0; TotAbs = 0; TotHub = 0;
    for (int b = 0; b < g_batch; b++) {
        int32_t sq = 0, ab = 0, hu = 0;
        for (int k = 0; k < g_k; k++) {
            int32_t d = (int32_t)Pred[b][k] - Tgt[b][k];
            int32_t a = d < 0 ? -d : d;
            sq += d * d / 16;
            ab += a;
            if (a <= DELTA) hu += d * d / 2;
            else hu += DELTA * (a - DELTA / 2);
        }
        SqE[b] = sq; AbsE[b] = ab; Hub[b] = hu;
        TotSq += sq; TotAbs += ab; TotHub += hu;
    }
    MeanSq = TotSq / (g_batch * g_k);
}

static int reference(void)
{
    for (int b = 0; b < g_batch; b++) { SqER[b] = 0; AbsER[b] = 0; HubR[b] = 0; }
    for (int k = g_k - 1; k >= 0; k--) {
        int b = 0;
        while (b < g_batch) {
            int32_t p = Pred[b][k], t = Tgt[b][k];
            int32_t hi = p > t ? p : t, lo = p > t ? t : p;
            int32_t a = hi - lo;
            SqER[b] += (a * a) / 16;
            AbsER[b] += a;
            HubR[b] += (a > DELTA) ? DELTA * a - DELTA * DELTA / 2 : (a * a) / 2;
            b++;
        }
    }
    int32_t ts = 0, ta = 0, th = 0;
    for (int b = 0; b < g_batch; b++) { ts += SqER[b]; ta += AbsER[b]; th += HubR[b]; }
    if (ts != TotSq) return 4;
    if (ta != TotAbs) return 5;
    if (th != TotHub) return 6;
    if (ts / (g_batch * g_k) != MeanSq) return 7;
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_batch = 23;
    g_k = 10;
    for (int b = 0; b < MAXB; b++)
        for (int k = 0; k < MAXK; k++) {
            Pred[b][k] = (int16_t)((b * 113 + k * 59 + 3) % 801 - 400);
            Tgt[b][k] = (int16_t)(Pred[b][k] + ((b * 7 + k * 11) % 41 - 20) * ((k % 3) + 1) * 3);
        }
    losses();
    int rc = reference();
    if (rc) return rc;
    uint32_t cs = 0;
    for (int b = 0; b < g_batch; b++) {
        if (SqE[b] != SqER[b]) return 1;
        if (AbsE[b] != AbsER[b]) return 2;
        if (Hub[b] != HubR[b]) return 3;
        cs = cs * 31u + (uint32_t)SqE[b];
        cs = cs * 31u + (uint32_t)AbsE[b];
        cs = cs * 31u + (uint32_t)Hub[b];
    }
    cs = cs * 31u + (uint32_t)MeanSq;
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
