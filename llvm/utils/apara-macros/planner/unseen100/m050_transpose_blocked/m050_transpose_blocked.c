/* Matrix transpose of a uint16 activation matrix using 8x8 tiles (with partial edge tiles);
   reference transposes with a single flat index loop. Rows and columns from globals. */
#include <stdint.h>

#define MAXR 40
#define MAXC 40
#define T 8

int g_r, g_c;
uint16_t A[MAXR][MAXC];
uint16_t B[MAXC][MAXR];
uint16_t BR[MAXC][MAXR];
int32_t g_checksum;

static void transpose_tiled(void)
{
    for (int r0 = 0; r0 < g_r; r0 += T) {
        int r1 = r0 + T < g_r ? r0 + T : g_r;
        for (int c0 = 0; c0 < g_c; c0 += T) {
            int c1 = c0 + T < g_c ? c0 + T : g_c;
            for (int r = r0; r < r1; r++)
                for (int c = c0; c < c1; c++)
                    B[c][r] = A[r][c];
        }
    }
}

static void reference(void)
{
    int total = g_r * g_c;
    int k = 0;
    while (k < total) {
        int c = k / g_r;
        int r = k % g_r;
        BR[c][r] = A[r][c];
        k++;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_r = 27;
    g_c = 37;
    for (int r = 0; r < MAXR; r++)
        for (int c = 0; c < MAXC; c++)
            A[r][c] = (uint16_t)((r * 1031 + c * 557 + 99) % 65521);
    transpose_tiled();
    reference();
    uint32_t cs = 0;
    for (int c = 0; c < g_c; c++)
        for (int r = 0; r < g_r; r++) {
            if (B[c][r] != BR[c][r]) return 1;
            cs = cs * 31u + B[c][r];
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
