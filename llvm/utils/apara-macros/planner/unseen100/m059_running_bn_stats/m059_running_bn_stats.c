/* Running batch-norm statistics over a stream of mini-batches: per-feature batch mean and
   variance of int16 samples, then running_mean = (15*running_mean + batch_mean)/16 and the same
   for variance; reference processes feature-outer, batch-inner. */
#include <stdint.h>

#define NBATCH 8
#define BS 16
#define F 6

int16_t Xs[NBATCH][BS][F];
int32_t RunMean[F], RunVar[F];
int32_t RunMeanR[F], RunVarR[F];
int32_t BatchMeanLog[NBATCH][F];
int32_t g_checksum;

static void running_stats(void)
{
    for (int f = 0; f < F; f++) { RunMean[f] = 0; RunVar[f] = 256; }
    for (int b = 0; b < NBATCH; b++) {
        int32_t s[F], ss[F];
        for (int f = 0; f < F; f++) { s[f] = 0; ss[f] = 0; }
        for (int i = 0; i < BS; i++)
            for (int f = 0; f < F; f++)
                s[f] += Xs[b][i][f];
        for (int f = 0; f < F; f++) s[f] /= BS;
        for (int i = 0; i < BS; i++)
            for (int f = 0; f < F; f++) {
                int32_t d = Xs[b][i][f] - s[f];
                ss[f] += d * d;
            }
        for (int f = 0; f < F; f++) {
            BatchMeanLog[b][f] = s[f];
            RunMean[f] = (15 * RunMean[f] + s[f]) / 16;
            RunVar[f] = (15 * RunVar[f] + ss[f] / BS) / 16;
        }
    }
}

static int reference(void)
{
    for (int f = F - 1; f >= 0; f--) {
        int32_t rm = 0, rv = 256;
        int b = 0;
        while (b < NBATCH) {
            int32_t tot = 0;
            for (int i = BS - 1; i >= 0; i--) tot += Xs[b][i][f];
            int32_t m = tot / BS;
            if (m != BatchMeanLog[b][f]) return 3;
            int32_t v = 0;
            for (int i = 0; i < BS; i++)
                v += (Xs[b][i][f] - m) * (Xs[b][i][f] - m);
            v = v / BS;
            rm = (rm * 15 + m) / 16;
            rv = (rv * 15 + v) / 16;
            b++;
        }
        RunMeanR[f] = rm;
        RunVarR[f] = rv;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    for (int b = 0; b < NBATCH; b++)
        for (int i = 0; i < BS; i++)
            for (int f = 0; f < F; f++)
                Xs[b][i][f] = (int16_t)((b * 331 + i * 113 + f * 47 + 19) % 1201 - 600 + f * 40 - b * 15);
    running_stats();
    int rc = reference();
    if (rc) return rc;
    uint32_t cs = 0;
    for (int f = 0; f < F; f++) {
        if (RunMean[f] != RunMeanR[f]) return 1;
        if (RunVar[f] != RunVarR[f]) return 2;
        cs = cs * 31u + (uint32_t)RunMean[f];
        cs = cs * 31u + (uint32_t)RunVar[f];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
