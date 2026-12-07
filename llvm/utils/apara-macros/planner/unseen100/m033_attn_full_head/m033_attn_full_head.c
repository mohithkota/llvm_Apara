/* One full integer attention head: scores = Q*K^T / 8, softmax-like weights
   w = max(0, 64 + (s - rowmax)/2) normalised to sum 256, output = weights * V / 256. */
#include <stdint.h>

#define L 12
#define D 8

int8_t Q[L][D], K[L][D], V[L][D];
int32_t Sc[L][L];
int32_t W[L][L];
int32_t Out[L][D];
int32_t OutR[L][D];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < L; i++)
        for (int d = 0; d < D; d++) {
            Q[i][d] = (int8_t)((i * 7 + d * 13 + 1) % 19 - 9);
            K[i][d] = (int8_t)((i * 11 + d * 5 + 4) % 17 - 8);
            V[i][d] = (int8_t)((i * 23 + d * 3 + 2) % 41 - 20);
        }
}

static void head_staged(void)
{
    for (int i = 0; i < L; i++)
        for (int j = 0; j < L; j++) {
            int32_t a = 0;
            for (int d = 0; d < D; d++)
                a += Q[i][d] * K[j][d];
            Sc[i][j] = a / 8;
        }
    for (int i = 0; i < L; i++) {
        int32_t mx = Sc[i][0];
        for (int j = 1; j < L; j++)
            if (Sc[i][j] > mx) mx = Sc[i][j];
        int32_t sum = 0;
        for (int j = 0; j < L; j++) {
            int32_t w = 64 + (Sc[i][j] - mx) / 2;
            if (w < 0) w = 0;
            W[i][j] = w;
            sum += w;
        }
        for (int j = 0; j < L; j++)
            W[i][j] = W[i][j] * 256 / sum;
    }
    for (int i = 0; i < L; i++)
        for (int d = 0; d < D; d++) {
            int32_t a = 0;
            for (int j = 0; j < L; j++)
                a += W[i][j] * V[j][d];
            Out[i][d] = a / 256;
        }
}

/* fused per-row reference: computes one row of scores, weights and output at a time */
static void head_fused(void)
{
    int i = 0;
    while (i < L) {
        int32_t s[L], w[L], acc[D];
        int32_t mx = 0;
        for (int j = L - 1; j >= 0; j--) {
            int32_t a = 0;
            int d = D;
            while (d-- > 0)
                a += (int32_t)K[j][d] * Q[i][d];
            s[j] = a / 8;
            if (j == L - 1 || s[j] > mx) mx = s[j];
        }
        int32_t sum = 0;
        for (int j = 0; j < L; j++) {
            int32_t diff = s[j] - mx;
            w[j] = diff <= -128 ? 0 : 64 + diff / 2;
            if (w[j] < 0) w[j] = 0;
            sum += w[j];
        }
        for (int d = 0; d < D; d++) acc[d] = 0;
        for (int j = 0; j < L; j++) {
            int32_t wn = (w[j] * 256) / sum;
            for (int d = 0; d < D; d++)
                acc[d] += wn * V[j][d];
        }
        for (int d = 0; d < D; d++)
            OutR[i][d] = acc[d] / 256;
        i++;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    head_staged();
    head_fused();
    uint32_t cs = 0;
    for (int i = 0; i < L; i++)
        for (int d = 0; d < D; d++) {
            if (Out[i][d] != OutR[i][d]) return 1 + i;
            cs = cs * 31u + (uint32_t)Out[i][d];
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
