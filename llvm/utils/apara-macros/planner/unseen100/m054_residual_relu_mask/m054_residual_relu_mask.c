/* Residual block tail: y = clamp(x + f*3/4 + skip, 0, 6*64) (ReLU6 in Q6), applied only where
   mask is set, else 0; also counts active outputs per row. Rows and columns from globals. */
#include <stdint.h>

#define MAXR 8
#define MAXC 64

int g_rows, g_cols;
int16_t Xa[MAXR][MAXC];
int16_t Fx[MAXR][MAXC];
int16_t Skip[MAXR][MAXC];
uint8_t Mask[MAXR][MAXC];
int16_t Y[MAXR][MAXC];
int16_t YR[MAXR][MAXC];
int32_t Active[MAXR];
int32_t g_checksum;

static void residual(void)
{
    for (int r = 0; r < g_rows; r++) {
        int32_t act = 0;
        for (int c = 0; c < g_cols; c++) {
            int32_t v = 0;
            if (Mask[r][c]) {
                v = (int32_t)Xa[r][c] + Fx[r][c] * 3 / 4 + Skip[r][c];
                if (v < 0) v = 0;
                if (v > 384) v = 384;
            }
            Y[r][c] = (int16_t)v;
            if (v > 0) act++;
        }
        Active[r] = act;
    }
}

static int reference(void)
{
    int i = 0;
    int r = 0, c = 0;
    int32_t act = 0;
    while (r < g_rows) {
        const int16_t *xr = Xa[r], *fr = Fx[r], *sr = Skip[r];
        int32_t v = xr[c] + (fr[c] * 3) / 4 + sr[c];
        v = v > 384 ? 384 : v;
        v = v < 0 ? 0 : v;
        v = v * (Mask[r][c] != 0);
        YR[r][c] = (int16_t)v;
        act += v != 0;
        i++;
        if (++c == g_cols) {
            if (act != Active[r]) return 3;
            act = 0;
            c = 0;
            r++;
        }
    }
    return i == g_rows * g_cols ? 0 : 4;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_rows = 6;
    g_cols = 45;
    for (int r = 0; r < MAXR; r++)
        for (int c = 0; c < MAXC; c++) {
            Xa[r][c] = (int16_t)((r * 131 + c * 17 + 3) % 601 - 300);
            Fx[r][c] = (int16_t)((r * 37 + c * 89 + 11) % 401 - 200);
            Skip[r][c] = (int16_t)((r * 7 + c * 5) % 121 - 40);
            Mask[r][c] = (uint8_t)(((r + c * 3) % 5) != 0);
        }
    residual();
    int rc = reference();
    if (rc) return rc;
    uint32_t cs = 0;
    for (int r = 0; r < g_rows; r++) {
        cs = cs * 31u + (uint32_t)Active[r];
        for (int c = 0; c < g_cols; c++) {
            if (Y[r][c] != YR[r][c]) return 1;
            cs = cs * 31u + (uint32_t)Y[r][c];
        }
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
