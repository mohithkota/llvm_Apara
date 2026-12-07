/* Symmetric rank-1 update A += alpha * x * x^T on an int32 symmetric matrix with int8 x: update only the
   lower triangle, then mirror it to the upper triangle. Size set at run time; reference recomputes every entry. */
#include <stdint.h>

#define MAXN 32

int g_n, g_alpha;
int32_t A[MAXN][MAXN];
int32_t A0[MAXN][MAXN];
int8_t x[MAXN];
int32_t g_checksum;

static void init(int n)
{
    for (int i = 0; i < n; i++) {
        x[i] = (int8_t)((i * 89 + 4) % 255 - 127);
        for (int j = 0; j <= i; j++) {
            int32_t v = (i * 3001 + j * 977 + i * j) % 50001 - 25000;
            A[i][j] = v;
            A[j][i] = v;
        }
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            A0[i][j] = A[i][j];
}

static void syr(int n, int alpha)
{
    for (int i = 0; i < n; i++) {
        int32_t ax = alpha * x[i];
        for (int j = 0; j <= i; j++)
            A[i][j] += ax * x[j];
    }
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            A[i][j] = A[j][i];
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 29;
    g_alpha = 3;
    init(g_n);
    syr(g_n, g_alpha);
    uint32_t cs = 0;
    const int32_t *a = &A[0][0];
    const int32_t *a0 = &A0[0][0];
    for (int e = 0; e < g_n * g_n; e++) {
        int i = e / g_n, j = e % g_n;
        int32_t expect = a0[i * MAXN + j] + g_alpha * ((int32_t)x[i] * (int32_t)x[j]);
        if (a[i * MAXN + j] != expect)
            return 31;
        cs = cs * 31u + (uint32_t)expect;
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
