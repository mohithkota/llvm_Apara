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
    for (int r = 0; r < H; r++) {
        for (int c = 0; c < W; c++) {
            int32_t acc = 0;
            for (int kr = 0; kr < 3; kr++) {
                int rr = r + kr - 1;
                if (rr < 0 || rr >= H) continue;
                for (int kc = 0; kc < 3; kc++) {
                    int cc = c + kc - 1;
                    if (cc < 0 || cc >= W) continue;
                    acc += (int32_t)g_img[rr * W + cc] * (int32_t)g_ker[kr * 3 + kc];
                }
            }
            g_out[r * W + c] = acc;
        }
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
