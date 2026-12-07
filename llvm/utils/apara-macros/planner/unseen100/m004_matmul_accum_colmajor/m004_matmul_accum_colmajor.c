/* Column-major int16 GEMM accumulating into an existing int32 output: C += A * B, loop order j-k-i.
   Reference keeps the original C and recomputes each element in i-j-k order with a dot product. */
#include <stdint.h>

#define N 20
#define K 20
#define M 18

int16_t A[K * N];   /* A(i,k) at A[k*N + i] */
int16_t B[M * K];   /* B(k,j) at B[j*K + k] */
int32_t C[M * N];   /* C(i,j) at C[j*N + i] */
int32_t C0[M * N];
int32_t g_checksum;

static void init(void)
{
    for (int k = 0; k < K; k++)
        for (int i = 0; i < N; i++)
            A[k * N + i] = (int16_t)((i * 41 + k * 17 + 3) % 601 - 300);
    for (int j = 0; j < M; j++)
        for (int k = 0; k < K; k++)
            B[j * K + k] = (int16_t)((j * 59 + k * 13 + 11) % 599 - 299);
    for (int j = 0; j < M; j++)
        for (int i = 0; i < N; i++) {
            C[j * N + i] = (i * 1009 + j * 313) % 20001 - 10000;
            C0[j * N + i] = C[j * N + i];
        }
}

static void gemm_jki(void)
{
    for (int j = 0; j < M; j++)
        for (int k = 0; k < K; k++) {
            int32_t b = B[j * K + k];
            for (int i = 0; i < N; i++)
                C[j * N + i] += A[k * N + i] * b;
        }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    gemm_jki();
    uint32_t cs = 0;
    int bad = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) {
            int32_t s = C0[j * N + i];
            for (int k = 0; k < K; k++)
                s += (int32_t)A[k * N + i] * (int32_t)B[j * K + k];
            if (s != C[j * N + i])
                bad++;
            cs = cs * 17u + (uint32_t)C[j * N + i];
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return bad ? 5 : 0;
}
