/* Batched small int8 matrix multiplies: C[b] = A[b] * B[b] for b < g_batch, each g_d x g_d (max 8).
   Batch count and size set at run time; reference uses flat offsets with j-outer order. */
#include <stdint.h>

#define MAXB 6
#define MAXD 8

int g_batch, g_d;
int8_t A[MAXB][MAXD][MAXD];
int8_t B[MAXB][MAXD][MAXD];
int32_t C[MAXB][MAXD][MAXD];
int32_t g_checksum;

static void init(void)
{
    for (int b = 0; b < g_batch; b++)
        for (int i = 0; i < g_d; i++)
            for (int j = 0; j < g_d; j++) {
                A[b][i][j] = (int8_t)((b * 17 + i * 23 + j * 7 + 2) % 211 - 105);
                B[b][i][j] = (int8_t)((b * 29 + i * 5 + j * 31 + 9) % 197 - 98);
            }
}

static void batched(int nb, int d)
{
    for (int b = 0; b < nb; b++)
        for (int i = 0; i < d; i++)
            for (int j = 0; j < d; j++) {
                int32_t acc = 0;
                for (int k = 0; k < d; k++)
                    acc += A[b][i][k] * B[b][k][j];
                C[b][i][j] = acc;
            }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_batch = 5;
    g_d = 7;
    init();
    batched(g_batch, g_d);

    const int8_t *fa = &A[0][0][0];
    const int8_t *fb = &B[0][0][0];
    const int32_t *fc = &C[0][0][0];
    const int plane = MAXD * MAXD;
    uint32_t cs = 0;
    for (int b = g_batch - 1; b >= 0; b--)
        for (int j = 0; j < g_d; j++)
            for (int i = 0; i < g_d; i++) {
                int32_t s = 0;
                for (int k = g_d - 1; k >= 0; k--)
                    s += (int32_t)fa[b * plane + i * MAXD + k] * (int32_t)fb[b * plane + k * MAXD + j];
                if (s != fc[b * plane + i * MAXD + j])
                    return 4;
                cs = cs * 131u + (uint32_t)s;
            }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
