/* Integer softmax-like row normalisation of an attention score matrix: subtract the row max,
   map each difference through a lookup-free piecewise-linear exp approximation (0..256),
   then normalise by the row sum to probabilities scaled to 1024. Sizes from globals. */
#include <stdint.h>

#define MAXR 16
#define MAXC 32

int g_rows;
int g_cols;
int16_t S[MAXR][MAXC];
uint16_t P[MAXR][MAXC];
uint16_t PR[MAXR][MAXC];
int32_t RowSum[MAXR];
int32_t g_checksum;

static int32_t approx_exp(int32_t d)  /* d <= 0 */
{
    int32_t t = -d;
    if (t >= 96) return 0;
    if (t >= 48) return (96 - t) / 3;
    if (t >= 16) return 16 + (48 - t) * 2;
    return 80 + (16 - t) * 11;
}

static void softmax_rows(void)
{
    for (int i = 0; i < g_rows; i++) {
        int32_t mx = S[i][0];
        for (int j = 1; j < g_cols; j++)
            if (S[i][j] > mx) mx = S[i][j];
        int32_t sum = 0;
        for (int j = 0; j < g_cols; j++) {
            int32_t e = approx_exp((int32_t)S[i][j] - mx);
            P[i][j] = (uint16_t)e;
            sum += e;
        }
        RowSum[i] = sum;
        for (int j = 0; j < g_cols; j++)
            P[i][j] = (uint16_t)(((int32_t)P[i][j] * 1024) / sum);
    }
}

static int softmax_reference(void)
{
    int r = g_rows - 1;
    while (r >= 0) {
        int c = g_cols - 1;
        int32_t mx = S[r][c];
        while (c > 0) {
            c--;
            if (mx < S[r][c]) mx = S[r][c];
        }
        int32_t sum = 0;
        int32_t tmp[MAXC];
        for (c = 0; c < g_cols; c++) {
            int32_t t = mx - S[r][c];
            int32_t e;
            if (t < 16) e = 256 - 11 * t;
            else if (t < 48) e = 112 - 2 * t;
            else if (t < 96) e = (96 - t) / 3;
            else e = 0;
            tmp[c] = e;
            sum += e;
        }
        if (sum != RowSum[r]) return 2;
        for (c = 0; c < g_cols; c++)
            PR[r][c] = (uint16_t)((tmp[c] << 10) / sum);
        r--;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_rows = 13;
    g_cols = 29;
    for (int i = 0; i < MAXR; i++)
        for (int j = 0; j < MAXC; j++)
            S[i][j] = (int16_t)(((i * 37 + j * 11 + 5) % 101 - 50) * 2 + (i % 3) * 7);
    softmax_rows();
    int rc = softmax_reference();
    if (rc) return rc;
    uint32_t cs = 0;
    for (int i = 0; i < g_rows; i++)
        for (int j = 0; j < g_cols; j++) {
            if (P[i][j] != PR[i][j]) return 1;
            cs = cs * 31u + P[i][j];
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
