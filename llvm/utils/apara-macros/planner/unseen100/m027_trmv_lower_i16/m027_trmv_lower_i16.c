/* Lower-triangular matrix times vector, y[i] = sum_{j<=i} L[i][j] * x[j], int16 data in a full 48x48 array
   (upper part filled with nonzero junk that must be ignored). Reference is column-oriented (axpy form). */
#include <stdint.h>

#define N 48

int16_t L[N][N];
int16_t x[N];
int32_t y[N];
int32_t yr[N];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < N; i++) {
        x[i] = (int16_t)((i * 613 + 17) % 2001 - 1000);
        for (int j = 0; j < N; j++)
            L[i][j] = (int16_t)((i * 97 + j * 31 + 5) % 1601 - 800);
    }
}

static void trmv(void)
{
    for (int i = 0; i < N; i++) {
        int32_t acc = 0;
        for (int j = 0; j <= i; j++)
            acc += L[i][j] * x[j];
        y[i] = acc;
    }
}

static void reference(void)
{
    for (int i = 0; i < N; i++)
        yr[i] = 0;
    for (int j = N - 1; j >= 0; j--) {
        int32_t xj = x[j];
        for (int i = j; i < N; i++)
            yr[i] += xj * L[i][j];
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    trmv();
    reference();
    uint32_t cs = 0;
    for (int i = 0; i < N; i++) {
        if (y[i] != yr[i])
            return 30;
        cs = cs * 31u + (uint32_t)y[i];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
