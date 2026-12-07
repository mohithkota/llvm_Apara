/* Depthwise 3x3 convolution (valid, stride 1): each int16 channel convolved with its own
   int16 kernel, int32 bias added; channel count and image size come from input scalars. */
#include <stdint.h>

#define MAXC 8
#define MAXH 12
#define MAXW 12
#define MAXOH (MAXH - 2)
#define MAXOW (MAXW - 2)

int16_t g_in[MAXC * MAXH * MAXW];
int16_t g_k[MAXC * 9];
int32_t g_bias[MAXC];
int32_t g_c;
int32_t g_h;
int32_t g_w;

int32_t g_out[MAXC * MAXOH * MAXOW];
int32_t g_ref[MAXC * MAXOH * MAXOW];
int32_t g_checksum;

int main(void)
{
    int32_t nc = g_c, h = g_h, w = g_w;
    if (nc < 0) nc = 0;
    if (nc > MAXC) nc = MAXC;
    if (h < 3) h = 3;
    if (h > MAXH) h = MAXH;
    if (w < 3) w = 3;
    if (w > MAXW) w = MAXW;
    int32_t oh = h - 2, ow = w - 2;

    /* KERNEL BEGIN */
    for (int32_t ch = 0; ch < nc; ch++) {
        const int16_t *src = &g_in[ch * MAXH * MAXW];
        const int16_t *k = &g_k[ch * 9];
        int32_t *dst = &g_out[ch * MAXOH * MAXOW];
        for (int32_t y = 0; y < oh; y++) {
            for (int32_t x = 0; x < ow; x++) {
                int32_t acc = g_bias[ch];
                for (int32_t ky = 0; ky < 3; ky++)
                    for (int32_t kx = 0; kx < 3; kx++)
                        acc += (int32_t)src[(y + ky) * MAXW + x + kx] * (int32_t)k[ky * 3 + kx];
                dst[y * MAXOW + x] = acc;
            }
        }
    }
    /* KERNEL END */

    /* reference: tap-outer order, accumulate whole output planes per tap */
    for (int32_t ch = 0; ch < nc; ch++) {
        int32_t y = 0;
        while (y < oh) {
            int32_t x = 0;
            while (x < ow) {
                g_ref[(ch * MAXOH + y) * MAXOW + x] = g_bias[ch];
                x++;
            }
            y++;
        }
    }
    for (int32_t t = 8; t >= 0; t--) {
        int32_t ky = t / 3, kx = t - 3 * (t / 3);
        for (int32_t ch = 0; ch < nc; ch++) {
            int32_t kv = g_k[ch * 9 + t];
            for (int32_t y = 0; y < oh; y++)
                for (int32_t x = 0; x < ow; x++)
                    g_ref[(ch * MAXOH + y) * MAXOW + x] +=
                        kv * g_in[(ch * MAXH + y + ky) * MAXW + (x + kx)];
        }
    }

    uint32_t sum = 0;
    for (int32_t ch = 0; ch < nc; ch++)
        for (int32_t y = 0; y < oh; y++)
            for (int32_t x = 0; x < ow; x++) {
                int32_t idx = (ch * MAXOH + y) * MAXOW + x;
                if (g_out[idx] != g_ref[idx]) return 3;
                sum = (sum ^ (uint32_t)g_out[idx]) * 16777619u;
            }
    g_checksum = (int32_t)sum;
    return 0;
}
