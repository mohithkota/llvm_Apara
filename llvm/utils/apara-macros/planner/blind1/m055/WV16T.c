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
        for (int k = 0; k < 96; k += 8) {                       /* 8 loads, then 8 stores */
            ap_word w0 = ap_ld_be64(fa + 4 * k), w1 = ap_ld_be64(fa + 4 * k + 4), w2 = ap_ld_be64(fa + 4 * k + 8), w3 = ap_ld_be64(fa + 4 * k + 12);
            ap_word w4 = ap_ld_be64(fa + 4 * k + 16), w5 = ap_ld_be64(fa + 4 * k + 20), w6 = ap_ld_be64(fa + 4 * k + 24), w7 = ap_ld_be64(fa + 4 * k + 28);
            ap_st_u64(ca + 4 * k, w0); ap_st_u64(ca + 4 * k + 4, w1); ap_st_u64(ca + 4 * k + 8, w2); ap_st_u64(ca + 4 * k + 12, w3);
            ap_st_u64(ca + 4 * k + 16, w4); ap_st_u64(ca + 4 * k + 20, w5); ap_st_u64(ca + 4 * k + 24, w6); ap_st_u64(ca + 4 * k + 28, w7);
        }
        ca[384] = fa[384];
        ca[385] = fb[0]; ca[386] = fb[1]; ca[387] = fb[2];
        for (int m = 0; m < 56; m += 8) {                       /* 9 loads, then 8 shifted stores */
            U v0 = (U)ap_ld_be64(fb + 4 * (m + 0));
            U v1 = (U)ap_ld_be64(fb + 4 * (m + 1));
            U v2 = (U)ap_ld_be64(fb + 4 * (m + 2));
            U v3 = (U)ap_ld_be64(fb + 4 * (m + 3));
            U v4 = (U)ap_ld_be64(fb + 4 * (m + 4));
            U v5 = (U)ap_ld_be64(fb + 4 * (m + 5));
            U v6 = (U)ap_ld_be64(fb + 4 * (m + 6));
            U v7 = (U)ap_ld_be64(fb + 4 * (m + 7));
            U v8 = (U)ap_ld_be64(fb + 4 * (m + 8));
            ap_st_u64(ca + 388 + 4 * (m + 0), (ap_word)((v0 << 48) | (v1 >> 16)));
            ap_st_u64(ca + 388 + 4 * (m + 1), (ap_word)((v1 << 48) | (v2 >> 16)));
            ap_st_u64(ca + 388 + 4 * (m + 2), (ap_word)((v2 << 48) | (v3 >> 16)));
            ap_st_u64(ca + 388 + 4 * (m + 3), (ap_word)((v3 << 48) | (v4 >> 16)));
            ap_st_u64(ca + 388 + 4 * (m + 4), (ap_word)((v4 << 48) | (v5 >> 16)));
            ap_st_u64(ca + 388 + 4 * (m + 5), (ap_word)((v5 << 48) | (v6 >> 16)));
            ap_st_u64(ca + 388 + 4 * (m + 6), (ap_word)((v6 << 48) | (v7 >> 16)));
            ap_st_u64(ca + 388 + 4 * (m + 7), (ap_word)((v7 << 48) | (v8 >> 16)));
        }
        ca[612] = fb[227]; ca[613] = fb[228]; ca[614] = fb[229]; ca[615] = fb[230];
    }
    {
        int16_t *fa = &Fa[0][0], *fb = &Fb[0][0];
        for (int g = 0; g < 18; g++) {
            ap_word x0 = (ap_word)(U)ap_ld_be64(fa + 4 * (0 + g));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x1 = (ap_word)(((U)ap_ld_be64(fa + 4 * (19 + g)) << 16) | ((U)ap_ld_be64(fa + 4 * (20 + g)) >> 48));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x2 = (ap_word)(((U)ap_ld_be64(fa + 4 * (38 + g)) << 32) | ((U)ap_ld_be64(fa + 4 * (39 + g)) >> 32));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x4 = (ap_word)(U)ap_ld_be64(fa + 4 * (77 + g));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x5 = (ap_word)(U)ap_ld_be64(fb + 4 * (0 + g));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x6 = (ap_word)(((U)ap_ld_be64(fb + 4 * (19 + g)) << 16) | ((U)ap_ld_be64(fb + 4 * (20 + g)) >> 48));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x7 = (ap_word)(((U)ap_ld_be64(fb + 4 * (38 + g)) << 32) | ((U)ap_ld_be64(fb + 4 * (39 + g)) >> 32));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            U r = (U)ap_vsub_vi16(ap_vadd_vi16(ap_vadd_vi16(ap_vadd_vi16(ap_vmul_vi16(x0, (ap_word)0xfffdfffdfffdfffdULL), ap_vmul_vi16(x1, (ap_word)0xfffefffefffefffeULL)), ap_vadd_vi16(x4, ap_vmul_vi16(x5, (ap_word)0x0002000200020002ULL))), ap_vadd_vi16(ap_vmul_vi16(x6, (ap_word)0x0003000300030003ULL), ap_vmul_vi16(x7, (ap_word)0x0004000400040004ULL))), x2);
            Mix[4 * g] = (int16_t)(r >> 48); Mix[4 * g + 1] = (int16_t)(r >> 32); Mix[4 * g + 2] = (int16_t)(r >> 16); Mix[4 * g + 3] = (int16_t)r;
        }
        for (int p = 72; p < HW; p++) { int32_t s = 0; for (int c = 0; c < CO; c++) s += Cat[c][p] * (c - 3); Mix[p] = s; }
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
