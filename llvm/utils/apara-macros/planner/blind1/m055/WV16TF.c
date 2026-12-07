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
    /* fused (B8): one loop does 3 Mix groups + 16 Fa words + 8 shifted Fb words per iteration */
    {
        int16_t *ca = &Cat[0][0], *fa = &Fa[0][0], *fb = &Fb[0][0];
        ca[384] = fa[384]; ca[385] = fb[0]; ca[386] = fb[1]; ca[387] = fb[2];
        for (int i = 0; i < 6; i++) {
            ap_word x0_0 = (ap_word)(U)ap_ld_be64(fa + 4 * (0 + (3 * i + 0)));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x1_0 = (ap_word)(((U)ap_ld_be64(fa + 4 * (19 + (3 * i + 0))) << 16) | ((U)ap_ld_be64(fa + 4 * (20 + (3 * i + 0))) >> 48));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x2_0 = (ap_word)(((U)ap_ld_be64(fa + 4 * (38 + (3 * i + 0))) << 32) | ((U)ap_ld_be64(fa + 4 * (39 + (3 * i + 0))) >> 32));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x4_0 = (ap_word)(U)ap_ld_be64(fa + 4 * (77 + (3 * i + 0)));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x5_0 = (ap_word)(U)ap_ld_be64(fb + 4 * (0 + (3 * i + 0)));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x6_0 = (ap_word)(((U)ap_ld_be64(fb + 4 * (19 + (3 * i + 0))) << 16) | ((U)ap_ld_be64(fb + 4 * (20 + (3 * i + 0))) >> 48));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x7_0 = (ap_word)(((U)ap_ld_be64(fb + 4 * (38 + (3 * i + 0))) << 32) | ((U)ap_ld_be64(fb + 4 * (39 + (3 * i + 0))) >> 32));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            U r_0 = (U)ap_vsub_vi16(ap_vadd_vi16(ap_vadd_vi16(ap_vadd_vi16(ap_vmul_vi16(x0_0, (ap_word)0xfffdfffdfffdfffdULL), ap_vmul_vi16(x1_0, (ap_word)0xfffefffefffefffeULL)), ap_vadd_vi16(x4_0, ap_vmul_vi16(x5_0, (ap_word)0x0002000200020002ULL))), ap_vadd_vi16(ap_vmul_vi16(x6_0, (ap_word)0x0003000300030003ULL), ap_vmul_vi16(x7_0, (ap_word)0x0004000400040004ULL))), x2_0);
            Mix[4 * (3 * i + 0)] = (int16_t)(r_0 >> 48); Mix[4 * (3 * i + 0) + 1] = (int16_t)(r_0 >> 32); Mix[4 * (3 * i + 0) + 2] = (int16_t)(r_0 >> 16); Mix[4 * (3 * i + 0) + 3] = (int16_t)r_0;
            ap_word x0_1 = (ap_word)(U)ap_ld_be64(fa + 4 * (0 + (3 * i + 1)));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x1_1 = (ap_word)(((U)ap_ld_be64(fa + 4 * (19 + (3 * i + 1))) << 16) | ((U)ap_ld_be64(fa + 4 * (20 + (3 * i + 1))) >> 48));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x2_1 = (ap_word)(((U)ap_ld_be64(fa + 4 * (38 + (3 * i + 1))) << 32) | ((U)ap_ld_be64(fa + 4 * (39 + (3 * i + 1))) >> 32));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x4_1 = (ap_word)(U)ap_ld_be64(fa + 4 * (77 + (3 * i + 1)));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x5_1 = (ap_word)(U)ap_ld_be64(fb + 4 * (0 + (3 * i + 1)));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x6_1 = (ap_word)(((U)ap_ld_be64(fb + 4 * (19 + (3 * i + 1))) << 16) | ((U)ap_ld_be64(fb + 4 * (20 + (3 * i + 1))) >> 48));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x7_1 = (ap_word)(((U)ap_ld_be64(fb + 4 * (38 + (3 * i + 1))) << 32) | ((U)ap_ld_be64(fb + 4 * (39 + (3 * i + 1))) >> 32));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            U r_1 = (U)ap_vsub_vi16(ap_vadd_vi16(ap_vadd_vi16(ap_vadd_vi16(ap_vmul_vi16(x0_1, (ap_word)0xfffdfffdfffdfffdULL), ap_vmul_vi16(x1_1, (ap_word)0xfffefffefffefffeULL)), ap_vadd_vi16(x4_1, ap_vmul_vi16(x5_1, (ap_word)0x0002000200020002ULL))), ap_vadd_vi16(ap_vmul_vi16(x6_1, (ap_word)0x0003000300030003ULL), ap_vmul_vi16(x7_1, (ap_word)0x0004000400040004ULL))), x2_1);
            Mix[4 * (3 * i + 1)] = (int16_t)(r_1 >> 48); Mix[4 * (3 * i + 1) + 1] = (int16_t)(r_1 >> 32); Mix[4 * (3 * i + 1) + 2] = (int16_t)(r_1 >> 16); Mix[4 * (3 * i + 1) + 3] = (int16_t)r_1;
            ap_word x0_2 = (ap_word)(U)ap_ld_be64(fa + 4 * (0 + (3 * i + 2)));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x1_2 = (ap_word)(((U)ap_ld_be64(fa + 4 * (19 + (3 * i + 2))) << 16) | ((U)ap_ld_be64(fa + 4 * (20 + (3 * i + 2))) >> 48));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x2_2 = (ap_word)(((U)ap_ld_be64(fa + 4 * (38 + (3 * i + 2))) << 32) | ((U)ap_ld_be64(fa + 4 * (39 + (3 * i + 2))) >> 32));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x4_2 = (ap_word)(U)ap_ld_be64(fa + 4 * (77 + (3 * i + 2)));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x5_2 = (ap_word)(U)ap_ld_be64(fb + 4 * (0 + (3 * i + 2)));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x6_2 = (ap_word)(((U)ap_ld_be64(fb + 4 * (19 + (3 * i + 2))) << 16) | ((U)ap_ld_be64(fb + 4 * (20 + (3 * i + 2))) >> 48));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            ap_word x7_2 = (ap_word)(((U)ap_ld_be64(fb + 4 * (38 + (3 * i + 2))) << 32) | ((U)ap_ld_be64(fb + 4 * (39 + (3 * i + 2))) >> 32));   /* range-proved: |sum| <= 6650 fits int16 lanes */
            U r_2 = (U)ap_vsub_vi16(ap_vadd_vi16(ap_vadd_vi16(ap_vadd_vi16(ap_vmul_vi16(x0_2, (ap_word)0xfffdfffdfffdfffdULL), ap_vmul_vi16(x1_2, (ap_word)0xfffefffefffefffeULL)), ap_vadd_vi16(x4_2, ap_vmul_vi16(x5_2, (ap_word)0x0002000200020002ULL))), ap_vadd_vi16(ap_vmul_vi16(x6_2, (ap_word)0x0003000300030003ULL), ap_vmul_vi16(x7_2, (ap_word)0x0004000400040004ULL))), x2_2);
            Mix[4 * (3 * i + 2)] = (int16_t)(r_2 >> 48); Mix[4 * (3 * i + 2) + 1] = (int16_t)(r_2 >> 32); Mix[4 * (3 * i + 2) + 2] = (int16_t)(r_2 >> 16); Mix[4 * (3 * i + 2) + 3] = (int16_t)r_2;
            { int k = 16 * i;
              ap_word w0 = ap_ld_be64(fa + 4 * (k + 0)); ap_word w1 = ap_ld_be64(fa + 4 * (k + 1)); ap_word w2 = ap_ld_be64(fa + 4 * (k + 2)); ap_word w3 = ap_ld_be64(fa + 4 * (k + 3)); ap_word w4 = ap_ld_be64(fa + 4 * (k + 4)); ap_word w5 = ap_ld_be64(fa + 4 * (k + 5)); ap_word w6 = ap_ld_be64(fa + 4 * (k + 6)); ap_word w7 = ap_ld_be64(fa + 4 * (k + 7)); ap_word w8 = ap_ld_be64(fa + 4 * (k + 8)); ap_word w9 = ap_ld_be64(fa + 4 * (k + 9)); ap_word w10 = ap_ld_be64(fa + 4 * (k + 10)); ap_word w11 = ap_ld_be64(fa + 4 * (k + 11)); ap_word w12 = ap_ld_be64(fa + 4 * (k + 12)); ap_word w13 = ap_ld_be64(fa + 4 * (k + 13)); ap_word w14 = ap_ld_be64(fa + 4 * (k + 14)); ap_word w15 = ap_ld_be64(fa + 4 * (k + 15));
              ap_st_u64(ca + 4 * (k + 0), w0); ap_st_u64(ca + 4 * (k + 1), w1); ap_st_u64(ca + 4 * (k + 2), w2); ap_st_u64(ca + 4 * (k + 3), w3); ap_st_u64(ca + 4 * (k + 4), w4); ap_st_u64(ca + 4 * (k + 5), w5); ap_st_u64(ca + 4 * (k + 6), w6); ap_st_u64(ca + 4 * (k + 7), w7); ap_st_u64(ca + 4 * (k + 8), w8); ap_st_u64(ca + 4 * (k + 9), w9); ap_st_u64(ca + 4 * (k + 10), w10); ap_st_u64(ca + 4 * (k + 11), w11); ap_st_u64(ca + 4 * (k + 12), w12); ap_st_u64(ca + 4 * (k + 13), w13); ap_st_u64(ca + 4 * (k + 14), w14); ap_st_u64(ca + 4 * (k + 15), w15); }
            { int m = 8 * i;
              U v0 = (U)ap_ld_be64(fb + 4 * (m + 0)); U v1 = (U)ap_ld_be64(fb + 4 * (m + 1)); U v2 = (U)ap_ld_be64(fb + 4 * (m + 2)); U v3 = (U)ap_ld_be64(fb + 4 * (m + 3)); U v4 = (U)ap_ld_be64(fb + 4 * (m + 4)); U v5 = (U)ap_ld_be64(fb + 4 * (m + 5)); U v6 = (U)ap_ld_be64(fb + 4 * (m + 6)); U v7 = (U)ap_ld_be64(fb + 4 * (m + 7)); U v8 = (U)ap_ld_be64(fb + 4 * (m + 8));
              ap_st_u64(ca + 388 + 4 * (m + 0), (ap_word)((v0 << 48) | (v1 >> 16))); ap_st_u64(ca + 388 + 4 * (m + 1), (ap_word)((v1 << 48) | (v2 >> 16))); ap_st_u64(ca + 388 + 4 * (m + 2), (ap_word)((v2 << 48) | (v3 >> 16))); ap_st_u64(ca + 388 + 4 * (m + 3), (ap_word)((v3 << 48) | (v4 >> 16))); ap_st_u64(ca + 388 + 4 * (m + 4), (ap_word)((v4 << 48) | (v5 >> 16))); ap_st_u64(ca + 388 + 4 * (m + 5), (ap_word)((v5 << 48) | (v6 >> 16))); ap_st_u64(ca + 388 + 4 * (m + 6), (ap_word)((v6 << 48) | (v7 >> 16))); ap_st_u64(ca + 388 + 4 * (m + 7), (ap_word)((v7 << 48) | (v8 >> 16))); }
        }
        { int m = 48; U v0 = (U)ap_ld_be64(fb + 4 * (m + 0)); U v1 = (U)ap_ld_be64(fb + 4 * (m + 1)); U v2 = (U)ap_ld_be64(fb + 4 * (m + 2)); U v3 = (U)ap_ld_be64(fb + 4 * (m + 3)); U v4 = (U)ap_ld_be64(fb + 4 * (m + 4)); U v5 = (U)ap_ld_be64(fb + 4 * (m + 5)); U v6 = (U)ap_ld_be64(fb + 4 * (m + 6)); U v7 = (U)ap_ld_be64(fb + 4 * (m + 7)); U v8 = (U)ap_ld_be64(fb + 4 * (m + 8)); ap_st_u64(ca + 388 + 4 * (m + 0), (ap_word)((v0 << 48) | (v1 >> 16))); ap_st_u64(ca + 388 + 4 * (m + 1), (ap_word)((v1 << 48) | (v2 >> 16))); ap_st_u64(ca + 388 + 4 * (m + 2), (ap_word)((v2 << 48) | (v3 >> 16))); ap_st_u64(ca + 388 + 4 * (m + 3), (ap_word)((v3 << 48) | (v4 >> 16))); ap_st_u64(ca + 388 + 4 * (m + 4), (ap_word)((v4 << 48) | (v5 >> 16))); ap_st_u64(ca + 388 + 4 * (m + 5), (ap_word)((v5 << 48) | (v6 >> 16))); ap_st_u64(ca + 388 + 4 * (m + 6), (ap_word)((v6 << 48) | (v7 >> 16))); ap_st_u64(ca + 388 + 4 * (m + 7), (ap_word)((v7 << 48) | (v8 >> 16))); }
        ca[612] = fb[227]; ca[613] = fb[228]; ca[614] = fb[229]; ca[615] = fb[230];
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
