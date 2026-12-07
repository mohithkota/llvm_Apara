/* Channel concatenation of two int16 feature maps (CHW layout: 5 + 3 channels of 7x11),
   followed by a 1x1 channel-mixing sum per pixel; reference concatenates with a single flat
   loop that selects the source by channel range. */
#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;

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
    for (int c = 0; c < C1; c++)
        for (int p = 0; p < HW; p++)
            Fa[c][p] = (int16_t)((c * 211 + p * 37 + 5) % 1001 - 500);
    for (int c = 0; c < C2; c++)
        for (int p = 0; p < HW; p++)
            Fb[c][p] = (int16_t)((c * 97 + p * 61 + 23) % 701 - 350);
    /* KERNEL BEGIN */
    {
    /* B1 word copies. Fa (770 bytes) -> Cat rows 0-4: same alignment, 96 words + 1 element.
       Fb -> Cat element 385 (byte offset 770 = 2 mod 8): dst word m (element 388+4m) = Fb[4m+3 .. 4m+6]
       = low lane of Fb word m and top 3 lanes of Fb word m+1 (lane 0 = lowest address, big-endian). */
    {
        int16_t *ca = &Cat[0][0], *fa = &Fa[0][0], *fb = &Fb[0][0];
        for (int k = 0; k < 96; k++) ap_st_u64(ca + 4 * k, ap_ld_be64(fa + 4 * k));
        ca[384] = fa[384];
        ca[385] = fb[0]; ca[386] = fb[1]; ca[387] = fb[2];
        ap_word prev = ap_ld_be64(fb);
        for (int m = 0; m < 56; m++) {
            ap_word nx = ap_ld_be64(fb + 4 * m + 4);
            ap_st_u64(ca + 388 + 4 * m, (ap_word)(((U)prev << 48) | ((U)nx >> 16)));
            prev = nx;
        }
        ca[612] = fb[227]; ca[613] = fb[228]; ca[614] = fb[229]; ca[615] = fb[230];
    }
    for (int p = 0; p < HW; p++) {
        int32_t s = 0;
        for (int c = 0; c < CO; c++)
            s += Cat[c][p] * (c - 3);
        Mix[p] = s;
    }
    }
    /* KERNEL END */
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
    return 0;
}
