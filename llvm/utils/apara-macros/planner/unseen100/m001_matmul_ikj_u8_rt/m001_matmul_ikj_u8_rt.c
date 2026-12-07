/* Uint8 matrix multiply C = A * B with uint32 accumulation in i-k-j (row broadcast) order.
   Sizes come from globals set at run time; reference uses while loops in i-j-k order. */
#include <stdint.h>

#define MAXN 16
#define MAXK 24
#define MAXM 16

int g_n, g_k, g_m;
uint8_t A[MAXN][MAXK];
uint8_t B[MAXK][MAXM];
uint32_t C[MAXN][MAXM];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < g_n; i++)
        for (int k = 0; k < g_k; k++)
            A[i][k] = (uint8_t)((i * 71 + k * 13 + 7) % 256);
    for (int k = 0; k < g_k; k++)
        for (int j = 0; j < g_m; j++)
            B[k][j] = (uint8_t)((k * 19 + j * 43 + 1) % 241);
}

static void matmul_ikj(int n, int kk, int m)
{
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            C[i][j] = 0;
        for (int k = 0; k < kk; k++) {
            uint32_t a = A[i][k];
            for (int j = 0; j < m; j++)
                C[i][j] += a * B[k][j];
        }
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 13;
    g_k = 20;
    g_m = 11;
    init();
    matmul_ikj(g_n, g_k, g_m);

    uint32_t cs = 0;
    int i = 0;
    while (i < g_n) {
        int j = 0;
        while (j < g_m) {
            uint32_t s = 0;
            int k = g_k - 1;
            while (k >= 0) {
                s += (uint32_t)A[i][k] * (uint32_t)B[k][j];
                k--;
            }
            if (s != C[i][j])
                return 2;
            cs = cs * 33u + C[i][j];
            j++;
        }
        i++;
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
