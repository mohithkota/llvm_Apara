/* Channel concatenation of two int16 feature maps (CHW layout: 5 + 3 channels of 7x11),
   followed by a 1x1 channel-mixing sum per pixel; reference concatenates with a single flat
   loop that selects the source by channel range. */
#include <stdint.h>

#define C1 5
#define C2 3
#define HW 77
#define CO (C1 + C2)

int16_t Fa[C1][HW];
int16_t Fb[C2][HW];
int16_t Cat[CO][HW];
int16_t CatR[CO][HW];
int32_t Mix[HW];
int32_t MixR[HW];
int32_t g_checksum;

static void concat(void)
{
    for (int c = 0; c < C1; c++)
        for (int p = 0; p < HW; p++)
            Cat[c][p] = Fa[c][p];
    for (int c = 0; c < C2; c++)
        for (int p = 0; p < HW; p++)
            Cat[C1 + c][p] = Fb[c][p];
    for (int p = 0; p < HW; p++) {
        int32_t s = 0;
        for (int c = 0; c < CO; c++)
            s += Cat[c][p] * (c - 3);
        Mix[p] = s;
    }
}

static void reference(void)
{
    int k = 0;
    while (k < CO * HW) {
        int c = k / HW, p = k % HW;
        CatR[c][p] = c < C1 ? Fa[c][p] : Fb[c - C1][p];
        k++;
    }
    for (int p = 0; p < HW; p++) MixR[p] = 0;
    for (int c = CO - 1; c >= 0; c--) {
        int32_t w = c - 3;
        for (int p = HW - 1; p >= 0; p--)
            MixR[p] += w * (c < C1 ? Fa[c][p] : Fb[c - C1][p]);
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    for (int c = 0; c < C1; c++)
        for (int p = 0; p < HW; p++)
            Fa[c][p] = (int16_t)((c * 211 + p * 37 + 5) % 1001 - 500);
    for (int c = 0; c < C2; c++)
        for (int p = 0; p < HW; p++)
            Fb[c][p] = (int16_t)((c * 97 + p * 61 + 23) % 701 - 350);
    concat();
    reference();
    uint32_t cs = 0;
    for (int c = 0; c < CO; c++)
        for (int p = 0; p < HW; p++) {
            if (Cat[c][p] != CatR[c][p]) return 1;
            cs = cs * 31u + (uint32_t)(uint16_t)Cat[c][p];
        }
    for (int p = 0; p < HW; p++) {
        if (Mix[p] != MixR[p]) return 2;
        cs = cs * 31u + (uint32_t)Mix[p];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
