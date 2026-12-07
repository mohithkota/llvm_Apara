#include <apara_c.h>
/* 2-D 3x3 convolution with zero padding (same-size output) on a small int8 image,
   int8 kernel, int32 output; fixed sizes. */
#include <stdint.h>

#define H 13
#define W 16

int8_t g_img[H * W];
int8_t g_ker[9];

int32_t g_out[H * W];
int32_t g_ref[H][W];
int32_t g_checksum;

int main(void)
{
    /* KERNEL BEGIN */
    /* APARA-C (hand conversion, two-compile flow): rules W (word loads) + P (tap words) + D ($dot $accumulate).
       Tap word T[kr][j]: kernel row kr placed so that output byte j of an image word sees image bytes j-1..j+1
       (big-endian: byte i of the word = bits 63-8i..56-8i). EL / ER: the neighbour word's edge byte. */
    ap_word T[3][8], EL[3], ER[3];
    for (int kr = 0; kr < 3; kr++) {
        unsigned long long k0 = (uint8_t)g_ker[kr * 3], k1 = (uint8_t)g_ker[kr * 3 + 1], k2 = (uint8_t)g_ker[kr * 3 + 2];
        for (int j = 0; j < 8; j++) {
            unsigned long long t = k1 << (56 - 8 * j);
            if (j >= 1) t |= k0 << (64 - 8 * j);
            if (j <= 6) t |= k2 << (48 - 8 * j);
            T[kr][j] = (ap_word)t;
        }
        EL[kr] = (ap_word)k0;               /* previous word, byte 7 */
        ER[kr] = (ap_word)(k2 << 56);       /* next word, byte 0 */
    }
    for (int r = 0; r < H; r++)
        for (int b = 0; b < W; b += 8)
            for (int j = 0; j < 8; j++) {
                ap_word acc = 0;
                for (int kr = 0; kr < 3; kr++) {
                    int rr = r + kr - 1;
                    if (rr < 0 || rr >= H) continue;            /* zero padding row */
                    const int8_t *row = &g_img[rr * W];
                    acc = ap_dot_acc_vi8(acc, ap_ld_be64(row + b), T[kr][j]);
                    if (j == 0 && b > 0) acc = ap_dot_acc_vi8(acc, ap_ld_be64(row + b - 8), EL[kr]);
                    if (j == 7 && b + 8 < W) acc = ap_dot_acc_vi8(acc, ap_ld_be64(row + b + 8), ER[kr]);
                }
                g_out[r * W + b + j] = (int32_t)acc;
            }
    /* KERNEL END */

    /* reference: scatter each input pixel into the outputs it touches */
    for (int r = 0; r < H; r++)
        for (int c = 0; c < W; c++)
            g_ref[r][c] = 0;
    int p = 0;
    while (p < H * W) {
        int ir = p / W, ic = p % W;
        int32_t v = g_img[p];
        int t = 0;
        while (t < 9) {
            int orow = ir - (t / 3) + 1;
            int ocol = ic - (t % 3) + 1;
            if (orow >= 0 && orow < H && ocol >= 0 && ocol < W)
                g_ref[orow][ocol] += v * g_ker[t];
            t++;
        }
        p++;
    }

    uint32_t sum = 0;
    for (int r = 0; r < H; r++)
        for (int c = 0; c < W; c++) {
            if (g_out[r * W + c] != g_ref[r][c]) return 2;
            sum = sum * 33u + (uint32_t)g_ref[r][c];
        }
    g_checksum = (int32_t)sum;
    return 0;
}
