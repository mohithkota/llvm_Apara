#include <apara_c.h>
/* Per-word bit statistics over 256 input uint32 words: popcount, parity, bit reversal and
   leading-zero count; checked against plain bit-by-bit loops. */
#include <stdint.h>

#define N 256

uint32_t g_w[N];

uint8_t g_pop[N];
uint8_t g_par[N];
uint32_t g_rev[N];
uint8_t g_clz[N];
uint32_t g_totalpop;
uint8_t g_rpop[N];
uint8_t g_rpar[N];
uint32_t g_rrev[N];
uint8_t g_rclz[N];
int32_t g_checksum;

int main(void)
{
/* KERNEL BEGIN */
    uint64_t tot = 0;
    for (int32_t k = 0; k < N / 2; k += 8) {
        uint32_t a0 = g_w[2 * k + 2*0], b0 = g_w[2 * k + 2*0 + 1];
        uint32_t a1 = g_w[2 * k + 2*1], b1 = g_w[2 * k + 2*1 + 1];
        uint32_t a2 = g_w[2 * k + 2*2], b2 = g_w[2 * k + 2*2 + 1];
        uint32_t a3 = g_w[2 * k + 2*3], b3 = g_w[2 * k + 2*3 + 1];
        uint32_t a4 = g_w[2 * k + 2*4], b4 = g_w[2 * k + 2*4 + 1];
        uint32_t a5 = g_w[2 * k + 2*5], b5 = g_w[2 * k + 2*5 + 1];
        uint32_t a6 = g_w[2 * k + 2*6], b6 = g_w[2 * k + 2*6 + 1];
        uint32_t a7 = g_w[2 * k + 2*7], b7 = g_w[2 * k + 2*7 + 1];
        uint64_t X0 = (uint64_t)ap_pack_64_32((ap_word)a0, (ap_word)b0);
        uint64_t X1 = (uint64_t)ap_pack_64_32((ap_word)a1, (ap_word)b1);
        uint64_t X2 = (uint64_t)ap_pack_64_32((ap_word)a2, (ap_word)b2);
        uint64_t X3 = (uint64_t)ap_pack_64_32((ap_word)a3, (ap_word)b3);
        uint64_t X4 = (uint64_t)ap_pack_64_32((ap_word)a4, (ap_word)b4);
        uint64_t X5 = (uint64_t)ap_pack_64_32((ap_word)a5, (ap_word)b5);
        uint64_t X6 = (uint64_t)ap_pack_64_32((ap_word)a6, (ap_word)b6);
        uint64_t X7 = (uint64_t)ap_pack_64_32((ap_word)a7, (ap_word)b7);
        uint64_t t1_0 = (X0 >> 1) & 0x5555555555555555ull;
        uint64_t t1_1 = (X1 >> 1) & 0x5555555555555555ull;
        uint64_t t1_2 = (X2 >> 1) & 0x5555555555555555ull;
        uint64_t t1_3 = (X3 >> 1) & 0x5555555555555555ull;
        uint64_t t1_4 = (X4 >> 1) & 0x5555555555555555ull;
        uint64_t t1_5 = (X5 >> 1) & 0x5555555555555555ull;
        uint64_t t1_6 = (X6 >> 1) & 0x5555555555555555ull;
        uint64_t t1_7 = (X7 >> 1) & 0x5555555555555555ull;
        uint64_t p0 = X0 - t1_0;
        uint64_t p1 = X1 - t1_1;
        uint64_t p2 = X2 - t1_2;
        uint64_t p3 = X3 - t1_3;
        uint64_t p4 = X4 - t1_4;
        uint64_t p5 = X5 - t1_5;
        uint64_t p6 = X6 - t1_6;
        uint64_t p7 = X7 - t1_7;
        uint64_t v0 = (p0 << 1) - t1_0;
        uint64_t v1 = (p1 << 1) - t1_1;
        uint64_t v2 = (p2 << 1) - t1_2;
        uint64_t v3 = (p3 << 1) - t1_3;
        uint64_t v4 = (p4 << 1) - t1_4;
        uint64_t v5 = (p5 << 1) - t1_5;
        uint64_t v6 = (p6 << 1) - t1_6;
        uint64_t v7 = (p7 << 1) - t1_7;
        p0 = (p0 & 0x3333333333333333ull) + ((p0 >> 2) & 0x3333333333333333ull);
        p1 = (p1 & 0x3333333333333333ull) + ((p1 >> 2) & 0x3333333333333333ull);
        p2 = (p2 & 0x3333333333333333ull) + ((p2 >> 2) & 0x3333333333333333ull);
        p3 = (p3 & 0x3333333333333333ull) + ((p3 >> 2) & 0x3333333333333333ull);
        p4 = (p4 & 0x3333333333333333ull) + ((p4 >> 2) & 0x3333333333333333ull);
        p5 = (p5 & 0x3333333333333333ull) + ((p5 >> 2) & 0x3333333333333333ull);
        p6 = (p6 & 0x3333333333333333ull) + ((p6 >> 2) & 0x3333333333333333ull);
        p7 = (p7 & 0x3333333333333333ull) + ((p7 >> 2) & 0x3333333333333333ull);
        uint32_t ph0 = (uint32_t)ap_dot_vu4(p0, 0x1111111100000000ull);
        uint32_t ph1 = (uint32_t)ap_dot_vu4(p1, 0x1111111100000000ull);
        uint32_t ph2 = (uint32_t)ap_dot_vu4(p2, 0x1111111100000000ull);
        uint32_t ph3 = (uint32_t)ap_dot_vu4(p3, 0x1111111100000000ull);
        uint32_t ph4 = (uint32_t)ap_dot_vu4(p4, 0x1111111100000000ull);
        uint32_t ph5 = (uint32_t)ap_dot_vu4(p5, 0x1111111100000000ull);
        uint32_t ph6 = (uint32_t)ap_dot_vu4(p6, 0x1111111100000000ull);
        uint32_t ph7 = (uint32_t)ap_dot_vu4(p7, 0x1111111100000000ull);
        uint32_t pl0 = (uint32_t)ap_dot_vu4(p0, 0x0000000011111111ull);
        uint32_t pl1 = (uint32_t)ap_dot_vu4(p1, 0x0000000011111111ull);
        uint32_t pl2 = (uint32_t)ap_dot_vu4(p2, 0x0000000011111111ull);
        uint32_t pl3 = (uint32_t)ap_dot_vu4(p3, 0x0000000011111111ull);
        uint32_t pl4 = (uint32_t)ap_dot_vu4(p4, 0x0000000011111111ull);
        uint32_t pl5 = (uint32_t)ap_dot_vu4(p5, 0x0000000011111111ull);
        uint32_t pl6 = (uint32_t)ap_dot_vu4(p6, 0x0000000011111111ull);
        uint32_t pl7 = (uint32_t)ap_dot_vu4(p7, 0x0000000011111111ull);
        tot = (uint64_t)ap_dot_acc_vu4((ap_word)tot, (ap_word)p0, 0x1111111111111111ull);
        tot = (uint64_t)ap_dot_acc_vu4((ap_word)tot, (ap_word)p1, 0x1111111111111111ull);
        tot = (uint64_t)ap_dot_acc_vu4((ap_word)tot, (ap_word)p2, 0x1111111111111111ull);
        tot = (uint64_t)ap_dot_acc_vu4((ap_word)tot, (ap_word)p3, 0x1111111111111111ull);
        tot = (uint64_t)ap_dot_acc_vu4((ap_word)tot, (ap_word)p4, 0x1111111111111111ull);
        tot = (uint64_t)ap_dot_acc_vu4((ap_word)tot, (ap_word)p5, 0x1111111111111111ull);
        tot = (uint64_t)ap_dot_acc_vu4((ap_word)tot, (ap_word)p6, 0x1111111111111111ull);
        tot = (uint64_t)ap_dot_acc_vu4((ap_word)tot, (ap_word)p7, 0x1111111111111111ull);
        g_pop[2 * k + 2*0] = (uint8_t)ph0; g_pop[2 * k + 2*0 + 1] = (uint8_t)pl0;
        g_pop[2 * k + 2*1] = (uint8_t)ph1; g_pop[2 * k + 2*1 + 1] = (uint8_t)pl1;
        g_pop[2 * k + 2*2] = (uint8_t)ph2; g_pop[2 * k + 2*2 + 1] = (uint8_t)pl2;
        g_pop[2 * k + 2*3] = (uint8_t)ph3; g_pop[2 * k + 2*3 + 1] = (uint8_t)pl3;
        g_pop[2 * k + 2*4] = (uint8_t)ph4; g_pop[2 * k + 2*4 + 1] = (uint8_t)pl4;
        g_pop[2 * k + 2*5] = (uint8_t)ph5; g_pop[2 * k + 2*5 + 1] = (uint8_t)pl5;
        g_pop[2 * k + 2*6] = (uint8_t)ph6; g_pop[2 * k + 2*6 + 1] = (uint8_t)pl6;
        g_pop[2 * k + 2*7] = (uint8_t)ph7; g_pop[2 * k + 2*7 + 1] = (uint8_t)pl7;
        g_par[2 * k + 2*0] = (uint8_t)(ph0 & 1u); g_par[2 * k + 2*0 + 1] = (uint8_t)(pl0 & 1u);
        g_par[2 * k + 2*1] = (uint8_t)(ph1 & 1u); g_par[2 * k + 2*1 + 1] = (uint8_t)(pl1 & 1u);
        g_par[2 * k + 2*2] = (uint8_t)(ph2 & 1u); g_par[2 * k + 2*2 + 1] = (uint8_t)(pl2 & 1u);
        g_par[2 * k + 2*3] = (uint8_t)(ph3 & 1u); g_par[2 * k + 2*3 + 1] = (uint8_t)(pl3 & 1u);
        g_par[2 * k + 2*4] = (uint8_t)(ph4 & 1u); g_par[2 * k + 2*4 + 1] = (uint8_t)(pl4 & 1u);
        g_par[2 * k + 2*5] = (uint8_t)(ph5 & 1u); g_par[2 * k + 2*5 + 1] = (uint8_t)(pl5 & 1u);
        g_par[2 * k + 2*6] = (uint8_t)(ph6 & 1u); g_par[2 * k + 2*6 + 1] = (uint8_t)(pl6 & 1u);
        g_par[2 * k + 2*7] = (uint8_t)(ph7 & 1u); g_par[2 * k + 2*7 + 1] = (uint8_t)(pl7 & 1u);
        v0 = ((v0 >> 2) & 0x3333333333333333ull) | ((v0 & 0x3333333333333333ull) << 2);
        v1 = ((v1 >> 2) & 0x3333333333333333ull) | ((v1 & 0x3333333333333333ull) << 2);
        v2 = ((v2 >> 2) & 0x3333333333333333ull) | ((v2 & 0x3333333333333333ull) << 2);
        v3 = ((v3 >> 2) & 0x3333333333333333ull) | ((v3 & 0x3333333333333333ull) << 2);
        v4 = ((v4 >> 2) & 0x3333333333333333ull) | ((v4 & 0x3333333333333333ull) << 2);
        v5 = ((v5 >> 2) & 0x3333333333333333ull) | ((v5 & 0x3333333333333333ull) << 2);
        v6 = ((v6 >> 2) & 0x3333333333333333ull) | ((v6 & 0x3333333333333333ull) << 2);
        v7 = ((v7 >> 2) & 0x3333333333333333ull) | ((v7 & 0x3333333333333333ull) << 2);
        v0 = ((v0 >> 4) & 0x0F0F0F0F0F0F0F0Full) | (uint64_t)ap_vmul_rep_vu8((ap_word)v0, 16);
        v1 = ((v1 >> 4) & 0x0F0F0F0F0F0F0F0Full) | (uint64_t)ap_vmul_rep_vu8((ap_word)v1, 16);
        v2 = ((v2 >> 4) & 0x0F0F0F0F0F0F0F0Full) | (uint64_t)ap_vmul_rep_vu8((ap_word)v2, 16);
        v3 = ((v3 >> 4) & 0x0F0F0F0F0F0F0F0Full) | (uint64_t)ap_vmul_rep_vu8((ap_word)v3, 16);
        v4 = ((v4 >> 4) & 0x0F0F0F0F0F0F0F0Full) | (uint64_t)ap_vmul_rep_vu8((ap_word)v4, 16);
        v5 = ((v5 >> 4) & 0x0F0F0F0F0F0F0F0Full) | (uint64_t)ap_vmul_rep_vu8((ap_word)v5, 16);
        v6 = ((v6 >> 4) & 0x0F0F0F0F0F0F0F0Full) | (uint64_t)ap_vmul_rep_vu8((ap_word)v6, 16);
        v7 = ((v7 >> 4) & 0x0F0F0F0F0F0F0F0Full) | (uint64_t)ap_vmul_rep_vu8((ap_word)v7, 16);
        v0 = ((v0 >> 8) & 0x00FF00FF00FF00FFull) | (uint64_t)ap_vmul_rep_vu16((ap_word)v0, 256);
        v1 = ((v1 >> 8) & 0x00FF00FF00FF00FFull) | (uint64_t)ap_vmul_rep_vu16((ap_word)v1, 256);
        v2 = ((v2 >> 8) & 0x00FF00FF00FF00FFull) | (uint64_t)ap_vmul_rep_vu16((ap_word)v2, 256);
        v3 = ((v3 >> 8) & 0x00FF00FF00FF00FFull) | (uint64_t)ap_vmul_rep_vu16((ap_word)v3, 256);
        v4 = ((v4 >> 8) & 0x00FF00FF00FF00FFull) | (uint64_t)ap_vmul_rep_vu16((ap_word)v4, 256);
        v5 = ((v5 >> 8) & 0x00FF00FF00FF00FFull) | (uint64_t)ap_vmul_rep_vu16((ap_word)v5, 256);
        v6 = ((v6 >> 8) & 0x00FF00FF00FF00FFull) | (uint64_t)ap_vmul_rep_vu16((ap_word)v6, 256);
        v7 = ((v7 >> 8) & 0x00FF00FF00FF00FFull) | (uint64_t)ap_vmul_rep_vu16((ap_word)v7, 256);
        v0 = ((v0 >> 16) & 0x0000FFFF0000FFFFull) | (uint64_t)ap_vmul_rep_vu32((ap_word)v0, 65536);
        v1 = ((v1 >> 16) & 0x0000FFFF0000FFFFull) | (uint64_t)ap_vmul_rep_vu32((ap_word)v1, 65536);
        v2 = ((v2 >> 16) & 0x0000FFFF0000FFFFull) | (uint64_t)ap_vmul_rep_vu32((ap_word)v2, 65536);
        v3 = ((v3 >> 16) & 0x0000FFFF0000FFFFull) | (uint64_t)ap_vmul_rep_vu32((ap_word)v3, 65536);
        v4 = ((v4 >> 16) & 0x0000FFFF0000FFFFull) | (uint64_t)ap_vmul_rep_vu32((ap_word)v4, 65536);
        v5 = ((v5 >> 16) & 0x0000FFFF0000FFFFull) | (uint64_t)ap_vmul_rep_vu32((ap_word)v5, 65536);
        v6 = ((v6 >> 16) & 0x0000FFFF0000FFFFull) | (uint64_t)ap_vmul_rep_vu32((ap_word)v6, 65536);
        v7 = ((v7 >> 16) & 0x0000FFFF0000FFFFull) | (uint64_t)ap_vmul_rep_vu32((ap_word)v7, 65536);
        g_rev[2 * k + 2*0] = (uint32_t)(v0 >> 32); g_rev[2 * k + 2*0 + 1] = (uint32_t)v0;
        g_rev[2 * k + 2*1] = (uint32_t)(v1 >> 32); g_rev[2 * k + 2*1 + 1] = (uint32_t)v1;
        g_rev[2 * k + 2*2] = (uint32_t)(v2 >> 32); g_rev[2 * k + 2*2 + 1] = (uint32_t)v2;
        g_rev[2 * k + 2*3] = (uint32_t)(v3 >> 32); g_rev[2 * k + 2*3 + 1] = (uint32_t)v3;
        g_rev[2 * k + 2*4] = (uint32_t)(v4 >> 32); g_rev[2 * k + 2*4 + 1] = (uint32_t)v4;
        g_rev[2 * k + 2*5] = (uint32_t)(v5 >> 32); g_rev[2 * k + 2*5 + 1] = (uint32_t)v5;
        g_rev[2 * k + 2*6] = (uint32_t)(v6 >> 32); g_rev[2 * k + 2*6 + 1] = (uint32_t)v6;
        g_rev[2 * k + 2*7] = (uint32_t)(v7 >> 32); g_rev[2 * k + 2*7 + 1] = (uint32_t)v7;
        uint64_t l0 = (uint64_t)v0 & (uint64_t)ap_vsub_vu32(0, (ap_word)v0);
        uint64_t l1 = (uint64_t)v1 & (uint64_t)ap_vsub_vu32(0, (ap_word)v1);
        uint64_t l2 = (uint64_t)v2 & (uint64_t)ap_vsub_vu32(0, (ap_word)v2);
        uint64_t l3 = (uint64_t)v3 & (uint64_t)ap_vsub_vu32(0, (ap_word)v3);
        uint64_t l4 = (uint64_t)v4 & (uint64_t)ap_vsub_vu32(0, (ap_word)v4);
        uint64_t l5 = (uint64_t)v5 & (uint64_t)ap_vsub_vu32(0, (ap_word)v5);
        uint64_t l6 = (uint64_t)v6 & (uint64_t)ap_vsub_vu32(0, (ap_word)v6);
        uint64_t l7 = (uint64_t)v7 & (uint64_t)ap_vsub_vu32(0, (ap_word)v7);
        uint64_t e0 = (uint64_t)ap_vsub_rep_vu32(ap_vcast_vf32_from_vu32((ap_word)l0) >> 23, 127);
        uint64_t e1 = (uint64_t)ap_vsub_rep_vu32(ap_vcast_vf32_from_vu32((ap_word)l1) >> 23, 127);
        uint64_t e2 = (uint64_t)ap_vsub_rep_vu32(ap_vcast_vf32_from_vu32((ap_word)l2) >> 23, 127);
        uint64_t e3 = (uint64_t)ap_vsub_rep_vu32(ap_vcast_vf32_from_vu32((ap_word)l3) >> 23, 127);
        uint64_t e4 = (uint64_t)ap_vsub_rep_vu32(ap_vcast_vf32_from_vu32((ap_word)l4) >> 23, 127);
        uint64_t e5 = (uint64_t)ap_vsub_rep_vu32(ap_vcast_vf32_from_vu32((ap_word)l5) >> 23, 127);
        uint64_t e6 = (uint64_t)ap_vsub_rep_vu32(ap_vcast_vf32_from_vu32((ap_word)l6) >> 23, 127);
        uint64_t e7 = (uint64_t)ap_vsub_rep_vu32(ap_vcast_vf32_from_vu32((ap_word)l7) >> 23, 127);
        uint32_t ch0 = (uint32_t)(e0 >> 32), cl0 = (uint32_t)e0;
        uint32_t ch1 = (uint32_t)(e1 >> 32), cl1 = (uint32_t)e1;
        uint32_t ch2 = (uint32_t)(e2 >> 32), cl2 = (uint32_t)e2;
        uint32_t ch3 = (uint32_t)(e3 >> 32), cl3 = (uint32_t)e3;
        uint32_t ch4 = (uint32_t)(e4 >> 32), cl4 = (uint32_t)e4;
        uint32_t ch5 = (uint32_t)(e5 >> 32), cl5 = (uint32_t)e5;
        uint32_t ch6 = (uint32_t)(e6 >> 32), cl6 = (uint32_t)e6;
        uint32_t ch7 = (uint32_t)(e7 >> 32), cl7 = (uint32_t)e7;
        g_clz[2 * k + 2*0] = (uint8_t)ap_cmov_eq_u32((ap_word)(v0 >> 32), 32, (ap_word)ch0); g_clz[2 * k + 2*0 + 1] = (uint8_t)ap_cmov_eq_u32((ap_word)(uint32_t)v0, 32, (ap_word)cl0);
        g_clz[2 * k + 2*1] = (uint8_t)ap_cmov_eq_u32((ap_word)(v1 >> 32), 32, (ap_word)ch1); g_clz[2 * k + 2*1 + 1] = (uint8_t)ap_cmov_eq_u32((ap_word)(uint32_t)v1, 32, (ap_word)cl1);
        g_clz[2 * k + 2*2] = (uint8_t)ap_cmov_eq_u32((ap_word)(v2 >> 32), 32, (ap_word)ch2); g_clz[2 * k + 2*2 + 1] = (uint8_t)ap_cmov_eq_u32((ap_word)(uint32_t)v2, 32, (ap_word)cl2);
        g_clz[2 * k + 2*3] = (uint8_t)ap_cmov_eq_u32((ap_word)(v3 >> 32), 32, (ap_word)ch3); g_clz[2 * k + 2*3 + 1] = (uint8_t)ap_cmov_eq_u32((ap_word)(uint32_t)v3, 32, (ap_word)cl3);
        g_clz[2 * k + 2*4] = (uint8_t)ap_cmov_eq_u32((ap_word)(v4 >> 32), 32, (ap_word)ch4); g_clz[2 * k + 2*4 + 1] = (uint8_t)ap_cmov_eq_u32((ap_word)(uint32_t)v4, 32, (ap_word)cl4);
        g_clz[2 * k + 2*5] = (uint8_t)ap_cmov_eq_u32((ap_word)(v5 >> 32), 32, (ap_word)ch5); g_clz[2 * k + 2*5 + 1] = (uint8_t)ap_cmov_eq_u32((ap_word)(uint32_t)v5, 32, (ap_word)cl5);
        g_clz[2 * k + 2*6] = (uint8_t)ap_cmov_eq_u32((ap_word)(v6 >> 32), 32, (ap_word)ch6); g_clz[2 * k + 2*6 + 1] = (uint8_t)ap_cmov_eq_u32((ap_word)(uint32_t)v6, 32, (ap_word)cl6);
        g_clz[2 * k + 2*7] = (uint8_t)ap_cmov_eq_u32((ap_word)(v7 >> 32), 32, (ap_word)ch7); g_clz[2 * k + 2*7 + 1] = (uint8_t)ap_cmov_eq_u32((ap_word)(uint32_t)v7, 32, (ap_word)cl7);
    }
    g_totalpop = (uint32_t)tot;

/* KERNEL END */

    /* reference: one bit at a time, words walked from the end */
    uint32_t rtotal = 0;
    int32_t i = N;
    while (i > 0) {
        i--;
        uint32_t x = g_w[i];
        uint32_t cnt = 0;
        uint32_t rv = 0;
        int32_t lead = -1;
        for (int32_t b = 31; b >= 0; b--) {
            uint32_t bit = (x >> b) & 1u;
            cnt += bit;
            rv |= bit << (31 - b);
            if (bit && lead < 0)
                lead = 31 - b;
        }
        g_rpop[i] = (uint8_t)cnt;
        g_rpar[i] = (uint8_t)(cnt % 2u);
        g_rrev[i] = rv;
        g_rclz[i] = (uint8_t)(lead < 0 ? 32 : lead);
        rtotal += cnt;
    }

    if (rtotal != g_totalpop)
        return 1;
    uint32_t cs = g_totalpop;
    for (int32_t k = 0; k < N; k++) {
        if (g_pop[k] != g_rpop[k])
            return 2;
        if (g_par[k] != g_rpar[k])
            return 3;
        if (g_rev[k] != g_rrev[k])
            return 4;
        if (g_clz[k] != g_rclz[k])
            return 5;
        cs = cs * 17u + g_rev[k] + ((uint32_t)g_clz[k] << 8) + g_pop[k] + g_par[k];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    return 0;
}
