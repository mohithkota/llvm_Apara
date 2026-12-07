/* Packed lower-triangular storage (row i holds L[i][0..i] at offset i*(i+1)/2), uint16 data:
   compute y = L^T x, i.e. y[j] = sum_{i>=j} L[i][j] * x[i]. Size set at run time; reference scatters row by row. */
#include <stdint.h>

#define MAXN 41
#define PACKED (MAXN * (MAXN + 1) / 2)

int g_n;
uint16_t Lp[PACKED];
uint16_t x[MAXN];
uint32_t y[MAXN];
uint32_t yr[MAXN];
int32_t g_checksum;

static void init(int n)
{
    for (int e = 0; e < n * (n + 1) / 2; e++)
        Lp[e] = (uint16_t)((e * 37 + 101) % 1000);
    for (int i = 0; i < n; i++)
        x[i] = (uint16_t)((i * 211 + 3) % 500);
}

static void trmv_t(int n)
{
    for (int j = 0; j < n; j++) {
        uint32_t acc = 0;
        for (int i = j; i < n; i++)
            acc += (uint32_t)Lp[i * (i + 1) / 2 + j] * x[i];
        y[j] = acc;
    }
}

static void reference(int n)
{
    for (int j = 0; j < n; j++)
        yr[j] = 0;
    int off = 0;
    for (int i = 0; i < n; i++) {
        uint32_t xi = x[i];
        for (int j = 0; j <= i; j++)
            yr[j] += Lp[off + j] * xi;
        off += i + 1;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 41;
    init(g_n);
    trmv_t(g_n);
    reference(g_n);
    uint32_t cs = 0;
    for (int j = 0; j < g_n; j++) {
        if (y[j] != yr[j])
            return 32;
        cs = cs * 31u + y[j];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
