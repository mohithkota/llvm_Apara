/* Sequence of rank-1 updates A[i][j] += X[r][i] * Y[r][j] for r < g_r on an int32 matrix with int16 vectors.
   Sizes set at run time; reference keeps the initial matrix and sums the update in column-outer order. */
#include <stdint.h>

#define MAXN 24
#define MAXM 24
#define MAXR 6

int g_n, g_m, g_r;
int32_t A[MAXN][MAXM];
int32_t A0[MAXN][MAXM];
int16_t X[MAXR][MAXN];
int16_t Y[MAXR][MAXM];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < g_n; i++)
        for (int j = 0; j < g_m; j++) {
            A[i][j] = (i * 7919 + j * 104729) % 200001 - 100000;
            A0[i][j] = A[i][j];
        }
    for (int r = 0; r < g_r; r++) {
        for (int i = 0; i < g_n; i++)
            X[r][i] = (int16_t)((r * 331 + i * 127 + 9) % 4001 - 2000);
        for (int j = 0; j < g_m; j++)
            Y[r][j] = (int16_t)((r * 53 + j * 271 + 1) % 3001 - 1500);
    }
}

static void updates(int n, int m, int nr)
{
    for (int r = 0; r < nr; r++)
        for (int i = 0; i < n; i++) {
            int32_t xi = X[r][i];
            for (int j = 0; j < m; j++)
                A[i][j] += xi * Y[r][j];
        }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 23;
    g_m = 19;
    g_r = 5;
    init();
    updates(g_n, g_m, g_r);
    uint32_t cs = 0;
    for (int j = 0; j < g_m; j++)
        for (int i = 0; i < g_n; i++) {
            int32_t s = 0;
            int r = g_r;
            while (r-- > 0)
                s += (int32_t)Y[r][j] * (int32_t)X[r][i];
            if (A0[i][j] + s != A[i][j])
                return 29;
            cs = cs * 31u + (uint32_t)A[i][j];
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
