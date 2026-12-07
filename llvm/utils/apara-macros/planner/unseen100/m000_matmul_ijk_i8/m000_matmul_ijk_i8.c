/* Int8 matrix multiply C = A * B (16x24 times 24x16) with int32 accumulation, i-j-k loop order.
   Reference recomputes with i-k-j order into a separate array. */
#include <stdint.h>

#define N 16
#define K 24
#define M 16

int8_t A[N][K];
int8_t B[K][M];
int32_t C[N][M];
int32_t R[N][M];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < N; i++)
        for (int k = 0; k < K; k++)
            A[i][k] = (int8_t)((i * 37 + k * 11 + 5) % 255 - 127);
    for (int k = 0; k < K; k++)
        for (int j = 0; j < M; j++)
            B[k][j] = (int8_t)((k * 53 + j * 29 + 3) % 251 - 125);
}

static void matmul(void)
{
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) {
            int32_t acc = 0;
            for (int k = 0; k < K; k++)
                acc += (int32_t)A[i][k] * (int32_t)B[k][j];
            C[i][j] = acc;
        }
}

static void reference(void)
{
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++)
            R[i][j] = 0;
        for (int k = 0; k < K; k++) {
            int32_t a = A[i][k];
            for (int j = 0; j < M; j++)
                R[i][j] += a * B[k][j];
        }
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    matmul();
    reference();
    uint32_t cs = 0;
    int bad = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) {
            if (C[i][j] != R[i][j])
                bad = 1;
            cs = cs * 31u + (uint32_t)C[i][j];
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return bad;
}
