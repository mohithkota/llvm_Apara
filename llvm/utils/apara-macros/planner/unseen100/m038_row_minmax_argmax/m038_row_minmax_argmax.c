/* Per-row min, max, argmax (first occurrence) and argmin (last occurrence) of an int16
   matrix, plus the per-row range; the reference scans each row backwards. */
#include <stdint.h>

#define R 15
#define C 40

int16_t X[R][C];
int16_t Mn[R], Mx[R];
uint8_t ArgMx[R], ArgMn[R];
int16_t Mn2[R], Mx2[R];
uint8_t ArgMx2[R], ArgMn2[R];
int32_t Range[R];
int32_t g_checksum;

static void scan_forward(void)
{
    for (int r = 0; r < R; r++) {
        int16_t mn = X[r][0], mx = X[r][0];
        int amx = 0, amn = 0;
        for (int c = 1; c < C; c++) {
            int16_t v = X[r][c];
            if (v > mx) { mx = v; amx = c; }
            if (v <= mn) { mn = v; amn = c; }
        }
        Mn[r] = mn; Mx[r] = mx;
        ArgMx[r] = (uint8_t)amx; ArgMn[r] = (uint8_t)amn;
        Range[r] = (int32_t)mx - mn;
    }
}

static void scan_backward(void)
{
    for (int r = 0; r < R; r++) {
        const int16_t *row = X[r];
        int c = C - 1;
        int amx = c, amn = c;
        while (c > 0) {
            c--;
            if (row[c] >= row[amx]) amx = c;
            if (row[c] < row[amn]) amn = c;
        }
        ArgMx2[r] = (uint8_t)amx; ArgMn2[r] = (uint8_t)amn;
        Mx2[r] = row[amx]; Mn2[r] = row[amn];
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++)
            X[r][c] = (int16_t)(((r * 31 + c * 7 + 3) % 47) * ((c * 13 + r) % 5 - 2) * 37);
    scan_forward();
    scan_backward();
    uint32_t cs = 0;
    for (int r = 0; r < R; r++) {
        if (Mn[r] != Mn2[r] || Mx[r] != Mx2[r]) return 1;
        if (ArgMx[r] != ArgMx2[r]) return 2;
        if (ArgMn[r] != ArgMn2[r]) return 3;
        if (Range[r] != (int32_t)Mx2[r] - Mn2[r]) return 4;
        cs = cs * 31u + (uint32_t)(uint16_t)Mn[r];
        cs = cs * 31u + (uint32_t)(uint16_t)Mx[r];
        cs = cs * 31u + ArgMx[r] * 64u + ArgMn[r];
        cs = cs * 31u + (uint32_t)Range[r];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
