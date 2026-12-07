/* Scatter-add of int16 values into 97 buckets with computed in-range indices (as in an embedding
   gradient), plus per-bucket counts and integer means; reference loops bucket-outer. */
#include <stdint.h>

#define N 500
#define NBK 97

int16_t Val[N];
uint8_t Idx[N];
int32_t Sum[NBK];
uint16_t Cnt[NBK];
int32_t Mean[NBK];
int32_t SumR[NBK];
int32_t g_checksum;

static void scatter(void)
{
    for (int b = 0; b < NBK; b++) { Sum[b] = 0; Cnt[b] = 0; }
    for (int i = 0; i < N; i++) {
        Sum[Idx[i]] += Val[i];
        Cnt[Idx[i]]++;
    }
    for (int b = 0; b < NBK; b++)
        Mean[b] = Cnt[b] ? Sum[b] / Cnt[b] : 0;
}

static int reference(void)
{
    for (int b = 0; b < NBK; b++) {
        int32_t s = 0, n = 0;
        for (int i = N - 1; i >= 0; i--) {
            if (Idx[i] == b) { s += Val[i]; n++; }
        }
        SumR[b] = s;
        if (n != Cnt[b]) return 3;
        int32_t m = 0;
        if (n > 0) m = s / n;
        if (m != Mean[b]) return 4;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    for (int i = 0; i < N; i++) {
        Val[i] = (int16_t)((i * 389 + 41) % 4001 - 2000);
        Idx[i] = (uint8_t)((i * 41 + 3) % NBK);
        if (i % 13 == 0) Idx[i] = (uint8_t)(i % 5);   /* a few hot buckets */
    }
    scatter();
    int rc = reference();
    if (rc) return rc;
    uint32_t cs = 0;
    for (int b = 0; b < NBK; b++) {
        if (Sum[b] != SumR[b]) return 1;
        cs = cs * 31u + (uint32_t)Sum[b];
        cs = cs * 31u + (uint32_t)Mean[b];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
