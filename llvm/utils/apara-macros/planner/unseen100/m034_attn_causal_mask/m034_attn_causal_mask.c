/* Causal (lower-triangular) masked attention weights: for row i only keys j <= i count.
   Scores are dot products of int16 vectors scaled by 1/4; masked softmax-like weights use a
   piecewise exp approximation and are normalised to sum 4096. Length from a global. */
#include <stdint.h>

#define MAXL 32
#define D 6

int g_len;
int16_t Q[MAXL][D], K[MAXL][D];
int32_t Score[MAXL][MAXL];
uint16_t Wt[MAXL][MAXL];
uint16_t WtR[MAXL][MAXL];
int32_t g_checksum;

static int32_t pexp(int32_t t) /* t >= 0 : distance below the max */
{
    if (t > 200) return 0;
    if (t > 100) return (200 - t) / 10;
    if (t > 40) return 10 + (100 - t);
    return 70 + (40 - t) * 3;
}

static void masked_weights(void)
{
    for (int i = 0; i < g_len; i++) {
        for (int j = 0; j < g_len; j++) {
            if (j > i) { Score[i][j] = -100000; continue; }
            int32_t a = 0;
            for (int d = 0; d < D; d++)
                a += (int32_t)Q[i][d] * K[j][d];
            Score[i][j] = a / 4;
        }
        int32_t mx = -100000;
        for (int j = 0; j < g_len; j++)
            if (Score[i][j] > mx) mx = Score[i][j];
        int32_t sum = 0;
        for (int j = 0; j < g_len; j++)
            sum += (j <= i) ? pexp(mx - Score[i][j]) : 0;
        for (int j = 0; j < g_len; j++) {
            int32_t e = (j <= i) ? pexp(mx - Score[i][j]) : 0;
            Wt[i][j] = (uint16_t)((e * 4096) / sum);
        }
    }
}

static void reference(void)
{
    for (int i = 0; i < MAXL; i++)
        for (int j = 0; j < MAXL; j++)
            WtR[i][j] = 0;
    int i = 0;
    while (i < g_len) {
        int32_t s[MAXL];
        int32_t mx = 0;
        int j = 0;
        while (j <= i) {
            int32_t a = 0;
            for (int d = D - 1; d >= 0; d--)
                a += (int32_t)K[j][d] * Q[i][d];
            s[j] = a / 4;
            if (j == 0 || s[j] > mx) mx = s[j];
            j++;
        }
        int32_t e[MAXL], sum = 0;
        for (j = i; j >= 0; j--) {
            e[j] = pexp(mx - s[j]);
            sum += e[j];
        }
        for (j = 0; j <= i; j++)
            WtR[i][j] = (uint16_t)((e[j] << 12) / sum);
        i++;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_len = 21;
    for (int i = 0; i < MAXL; i++)
        for (int d = 0; d < D; d++) {
            Q[i][d] = (int16_t)((i * 41 + d * 19 + 7) % 61 - 30);
            K[i][d] = (int16_t)((i * 17 + d * 43 + 2) % 53 - 26);
        }
    masked_weights();
    reference();
    uint32_t cs = 0;
    for (int i = 0; i < g_len; i++)
        for (int j = 0; j < g_len; j++) {
            if (Wt[i][j] != WtR[i][j]) return 1;
            cs = cs * 31u + Wt[i][j];
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
