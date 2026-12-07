/* Attention score matrix: S[i][j] = sum_d Q[i][d] * K[j][d] (Q times K-transposed),
   int8 queries/keys with int32 scores, then each score scaled down by 4 (truncating). */
#include <stdint.h>

#define L 24
#define D 16

int8_t Q[L][D];
int8_t K[L][D];
int32_t S[L][L];
int32_t R[L][L];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < L; i++)
        for (int d = 0; d < D; d++) {
            Q[i][d] = (int8_t)((i * 37 + d * 11 + 5) % 23 - 11);
            K[i][d] = (int8_t)((i * 13 + d * 29 + 3) % 31 - 15);
        }
}

static void qk_scores(void)
{
    for (int i = 0; i < L; i++) {
        for (int j = 0; j < L; j++) {
            int32_t acc = 0;
            for (int d = 0; d < D; d++)
                acc += (int32_t)Q[i][d] * (int32_t)K[j][d];
            S[i][j] = acc / 4;
        }
    }
}

static void qk_reference(void)
{
    int i = 0;
    while (i < L) {
        int j = 0;
        while (j < L) {
            R[i][j] = 0;
            j++;
        }
        i++;
    }
    for (int d = 0; d < D; d++) {
        for (int j = L - 1; j >= 0; j--) {
            int32_t kv = K[j][d];
            for (int ii = 0; ii < L; ii++)
                R[ii][j] += kv * Q[ii][d];
        }
    }
    for (int k = 0; k < L * L; k++) {
        int r = k / L, c = k % L;
        R[r][c] = R[r][c] / 4;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    qk_scores();
    qk_reference();
    uint32_t cs = 0;
    int bad = 0;
    for (int i = 0; i < L; i++)
        for (int j = 0; j < L; j++) {
            if (S[i][j] != R[i][j]) bad = 1;
            cs = cs * 31u + (uint32_t)S[i][j];
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return bad;
}
