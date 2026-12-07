/* Layout conversion of an int8 feature map: NCHW -> NHWC with nested loops, then NHWC -> NCHW
   back; reference converts using a flat index decomposed with division and modulo. */
#include <stdint.h>

#define NB 2
#define CH 6
#define HH 7
#define WW 9
#define TOT (NB * CH * HH * WW)

int8_t Nchw[TOT];
int8_t Nhwc[TOT];
int8_t Back[TOT];
int8_t NhwcR[TOT];
int32_t g_checksum;

static void convert(void)
{
    for (int n = 0; n < NB; n++)
        for (int c = 0; c < CH; c++)
            for (int h = 0; h < HH; h++)
                for (int w = 0; w < WW; w++)
                    Nhwc[((n * HH + h) * WW + w) * CH + c] = Nchw[((n * CH + c) * HH + h) * WW + w];
    for (int n = 0; n < NB; n++)
        for (int h = 0; h < HH; h++)
            for (int w = 0; w < WW; w++)
                for (int c = 0; c < CH; c++)
                    Back[((n * CH + c) * HH + h) * WW + w] = Nhwc[((n * HH + h) * WW + w) * CH + c];
}

static void reference(void)
{
    int dst = 0;
    while (dst < TOT) {
        int c = dst % CH;
        int rest = dst / CH;
        int w = rest % WW;
        rest /= WW;
        int h = rest % HH;
        int n = rest / HH;
        int src = n * CH * HH * WW + c * HH * WW + h * WW + w;
        NhwcR[dst] = Nchw[src];
        dst++;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    for (int i = 0; i < TOT; i++)
        Nchw[i] = (int8_t)((i * 53 + 17) % 251 - 125);
    convert();
    reference();
    uint32_t cs = 0;
    for (int i = 0; i < TOT; i++) {
        if (Nhwc[i] != NhwcR[i]) return 1;
        if (Back[i] != Nchw[i]) return 2;
        cs = cs * 31u + (uint32_t)(uint8_t)Nhwc[i];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
