/* Int16 matrix product with the second operand stored transposed: C[i][j] = sum_k A[i][k] * Bt[j][k].
   Reference walks flat element offsets in k-i-j order. */
#include <stdint.h>

#define N 12
#define K 32
#define M 12

int16_t A[N][K];
int16_t Bt[M][K];
int32_t C[N][M];
int32_t R[N][M];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < N; i++)
        for (int k = 0; k < K; k++)
            A[i][k] = (int16_t)((i * 131 + k * 47 + 17) % 2001 - 1000);
    for (int j = 0; j < M; j++)
        for (int k = 0; k < K; k++)
            Bt[j][k] = (int16_t)((j * 89 + k * 61 + 5) % 1999 - 999);
}

static void matmul_bt(void)
{
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) {
            int32_t acc = 0;
            for (int k = 0; k < K; k++)
                acc += A[i][k] * Bt[j][k];
            C[i][j] = acc;
        }
}

static void reference(void)
{
    const int16_t *pa = &A[0][0];
    const int16_t *pb = &Bt[0][0];
    int32_t *pr = &R[0][0];
    for (int e = 0; e < N * M; e++)
        pr[e] = 0;
    for (int k = 0; k < K; k++)
        for (int i = 0; i < N; i++) {
            int32_t a = pa[i * K + k];
            for (int j = 0; j < M; j++)
                pr[i * M + j] += a * pb[j * K + k];
        }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    matmul_bt();
    reference();
    uint32_t cs = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) {
            if (C[i][j] != R[i][j])
                return 3;
            cs ^= (uint32_t)C[i][j] + 0x9e3779b9u + (cs << 6) + (cs >> 2);
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
