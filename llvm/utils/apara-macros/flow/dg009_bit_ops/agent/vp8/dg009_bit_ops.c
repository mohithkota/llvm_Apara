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
        uint64_t p0 = X0 - ((X0 >> 1) & 0x5555555555555555ull);
        uint64_t p1 = X1 - ((X1 >> 1) & 0x5555555555555555ull);
        uint64_t p2 = X2 - ((X2 >> 1) & 0x5555555555555555ull);
        uint64_t p3 = X3 - ((X3 >> 1) & 0x5555555555555555ull);
        uint64_t p4 = X4 - ((X4 >> 1) & 0x5555555555555555ull);
        uint64_t p5 = X5 - ((X5 >> 1) & 0x5555555555555555ull);
        uint64_t p6 = X6 - ((X6 >> 1) & 0x5555555555555555ull);
        uint64_t p7 = X7 - ((X7 >> 1) & 0x5555555555555555ull);
        p0 = (p0 & 0x3333333333333333ull) + ((p0 >> 2) & 0x3333333333333333ull);
        p1 = (p1 & 0x3333333333333333ull) + ((p1 >> 2) & 0x3333333333333333ull);
        p2 = (p2 & 0x3333333333333333ull) + ((p2 >> 2) & 0x3333333333333333ull);
        p3 = (p3 & 0x3333333333333333ull) + ((p3 >> 2) & 0x3333333333333333ull);
        p4 = (p4 & 0x3333333333333333ull) + ((p4 >> 2) & 0x3333333333333333ull);
        p5 = (p5 & 0x3333333333333333ull) + ((p5 >> 2) & 0x3333333333333333ull);
        p6 = (p6 & 0x3333333333333333ull) + ((p6 >> 2) & 0x3333333333333333ull);
        p7 = (p7 & 0x3333333333333333ull) + ((p7 >> 2) & 0x3333333333333333ull);
        p0 = (p0 + (p0 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        p1 = (p1 + (p1 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        p2 = (p2 + (p2 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        p3 = (p3 + (p3 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        p4 = (p4 + (p4 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        p5 = (p5 + (p5 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        p6 = (p6 + (p6 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        p7 = (p7 + (p7 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        uint32_t ph0 = (uint32_t)ap_dot_vu8(p0, 0x0101010100000000ull);
        uint32_t ph1 = (uint32_t)ap_dot_vu8(p1, 0x0101010100000000ull);
        uint32_t ph2 = (uint32_t)ap_dot_vu8(p2, 0x0101010100000000ull);
        uint32_t ph3 = (uint32_t)ap_dot_vu8(p3, 0x0101010100000000ull);
        uint32_t ph4 = (uint32_t)ap_dot_vu8(p4, 0x0101010100000000ull);
        uint32_t ph5 = (uint32_t)ap_dot_vu8(p5, 0x0101010100000000ull);
        uint32_t ph6 = (uint32_t)ap_dot_vu8(p6, 0x0101010100000000ull);
        uint32_t ph7 = (uint32_t)ap_dot_vu8(p7, 0x0101010100000000ull);
        uint32_t pl0 = (uint32_t)ap_dot_vu8(p0, 0x0000000001010101ull);
        uint32_t pl1 = (uint32_t)ap_dot_vu8(p1, 0x0000000001010101ull);
        uint32_t pl2 = (uint32_t)ap_dot_vu8(p2, 0x0000000001010101ull);
        uint32_t pl3 = (uint32_t)ap_dot_vu8(p3, 0x0000000001010101ull);
        uint32_t pl4 = (uint32_t)ap_dot_vu8(p4, 0x0000000001010101ull);
        uint32_t pl5 = (uint32_t)ap_dot_vu8(p5, 0x0000000001010101ull);
        uint32_t pl6 = (uint32_t)ap_dot_vu8(p6, 0x0000000001010101ull);
        uint32_t pl7 = (uint32_t)ap_dot_vu8(p7, 0x0000000001010101ull);
        tot += ph0 + pl0;
        tot += ph1 + pl1;
        tot += ph2 + pl2;
        tot += ph3 + pl3;
        tot += ph4 + pl4;
        tot += ph5 + pl5;
        tot += ph6 + pl6;
        tot += ph7 + pl7;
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
        uint64_t v0 = X0;
        uint64_t v1 = X1;
        uint64_t v2 = X2;
        uint64_t v3 = X3;
        uint64_t v4 = X4;
        uint64_t v5 = X5;
        uint64_t v6 = X6;
        uint64_t v7 = X7;
        v0 = ((v0 >> 1) & 0x5555555555555555ull) | ((v0 & 0x5555555555555555ull) << 1);
        v1 = ((v1 >> 1) & 0x5555555555555555ull) | ((v1 & 0x5555555555555555ull) << 1);
        v2 = ((v2 >> 1) & 0x5555555555555555ull) | ((v2 & 0x5555555555555555ull) << 1);
        v3 = ((v3 >> 1) & 0x5555555555555555ull) | ((v3 & 0x5555555555555555ull) << 1);
        v4 = ((v4 >> 1) & 0x5555555555555555ull) | ((v4 & 0x5555555555555555ull) << 1);
        v5 = ((v5 >> 1) & 0x5555555555555555ull) | ((v5 & 0x5555555555555555ull) << 1);
        v6 = ((v6 >> 1) & 0x5555555555555555ull) | ((v6 & 0x5555555555555555ull) << 1);
        v7 = ((v7 >> 1) & 0x5555555555555555ull) | ((v7 & 0x5555555555555555ull) << 1);
        v0 = ((v0 >> 2) & 0x3333333333333333ull) | ((v0 & 0x3333333333333333ull) << 2);
        v1 = ((v1 >> 2) & 0x3333333333333333ull) | ((v1 & 0x3333333333333333ull) << 2);
        v2 = ((v2 >> 2) & 0x3333333333333333ull) | ((v2 & 0x3333333333333333ull) << 2);
        v3 = ((v3 >> 2) & 0x3333333333333333ull) | ((v3 & 0x3333333333333333ull) << 2);
        v4 = ((v4 >> 2) & 0x3333333333333333ull) | ((v4 & 0x3333333333333333ull) << 2);
        v5 = ((v5 >> 2) & 0x3333333333333333ull) | ((v5 & 0x3333333333333333ull) << 2);
        v6 = ((v6 >> 2) & 0x3333333333333333ull) | ((v6 & 0x3333333333333333ull) << 2);
        v7 = ((v7 >> 2) & 0x3333333333333333ull) | ((v7 & 0x3333333333333333ull) << 2);
        v0 = ((v0 >> 4) & 0x0F0F0F0F0F0F0F0Full) | ((v0 & 0x0F0F0F0F0F0F0F0Full) << 4);
        v1 = ((v1 >> 4) & 0x0F0F0F0F0F0F0F0Full) | ((v1 & 0x0F0F0F0F0F0F0F0Full) << 4);
        v2 = ((v2 >> 4) & 0x0F0F0F0F0F0F0F0Full) | ((v2 & 0x0F0F0F0F0F0F0F0Full) << 4);
        v3 = ((v3 >> 4) & 0x0F0F0F0F0F0F0F0Full) | ((v3 & 0x0F0F0F0F0F0F0F0Full) << 4);
        v4 = ((v4 >> 4) & 0x0F0F0F0F0F0F0F0Full) | ((v4 & 0x0F0F0F0F0F0F0F0Full) << 4);
        v5 = ((v5 >> 4) & 0x0F0F0F0F0F0F0F0Full) | ((v5 & 0x0F0F0F0F0F0F0F0Full) << 4);
        v6 = ((v6 >> 4) & 0x0F0F0F0F0F0F0F0Full) | ((v6 & 0x0F0F0F0F0F0F0F0Full) << 4);
        v7 = ((v7 >> 4) & 0x0F0F0F0F0F0F0F0Full) | ((v7 & 0x0F0F0F0F0F0F0F0Full) << 4);
        v0 = ((v0 >> 8) & 0x00FF00FF00FF00FFull) | ((v0 & 0x00FF00FF00FF00FFull) << 8);
        v1 = ((v1 >> 8) & 0x00FF00FF00FF00FFull) | ((v1 & 0x00FF00FF00FF00FFull) << 8);
        v2 = ((v2 >> 8) & 0x00FF00FF00FF00FFull) | ((v2 & 0x00FF00FF00FF00FFull) << 8);
        v3 = ((v3 >> 8) & 0x00FF00FF00FF00FFull) | ((v3 & 0x00FF00FF00FF00FFull) << 8);
        v4 = ((v4 >> 8) & 0x00FF00FF00FF00FFull) | ((v4 & 0x00FF00FF00FF00FFull) << 8);
        v5 = ((v5 >> 8) & 0x00FF00FF00FF00FFull) | ((v5 & 0x00FF00FF00FF00FFull) << 8);
        v6 = ((v6 >> 8) & 0x00FF00FF00FF00FFull) | ((v6 & 0x00FF00FF00FF00FFull) << 8);
        v7 = ((v7 >> 8) & 0x00FF00FF00FF00FFull) | ((v7 & 0x00FF00FF00FF00FFull) << 8);
        v0 = ((v0 >> 16) & 0x0000FFFF0000FFFFull) | ((v0 & 0x0000FFFF0000FFFFull) << 16);
        v1 = ((v1 >> 16) & 0x0000FFFF0000FFFFull) | ((v1 & 0x0000FFFF0000FFFFull) << 16);
        v2 = ((v2 >> 16) & 0x0000FFFF0000FFFFull) | ((v2 & 0x0000FFFF0000FFFFull) << 16);
        v3 = ((v3 >> 16) & 0x0000FFFF0000FFFFull) | ((v3 & 0x0000FFFF0000FFFFull) << 16);
        v4 = ((v4 >> 16) & 0x0000FFFF0000FFFFull) | ((v4 & 0x0000FFFF0000FFFFull) << 16);
        v5 = ((v5 >> 16) & 0x0000FFFF0000FFFFull) | ((v5 & 0x0000FFFF0000FFFFull) << 16);
        v6 = ((v6 >> 16) & 0x0000FFFF0000FFFFull) | ((v6 & 0x0000FFFF0000FFFFull) << 16);
        v7 = ((v7 >> 16) & 0x0000FFFF0000FFFFull) | ((v7 & 0x0000FFFF0000FFFFull) << 16);
        g_rev[2 * k + 2*0] = (uint32_t)(v0 >> 32); g_rev[2 * k + 2*0 + 1] = (uint32_t)v0;
        g_rev[2 * k + 2*1] = (uint32_t)(v1 >> 32); g_rev[2 * k + 2*1 + 1] = (uint32_t)v1;
        g_rev[2 * k + 2*2] = (uint32_t)(v2 >> 32); g_rev[2 * k + 2*2 + 1] = (uint32_t)v2;
        g_rev[2 * k + 2*3] = (uint32_t)(v3 >> 32); g_rev[2 * k + 2*3 + 1] = (uint32_t)v3;
        g_rev[2 * k + 2*4] = (uint32_t)(v4 >> 32); g_rev[2 * k + 2*4 + 1] = (uint32_t)v4;
        g_rev[2 * k + 2*5] = (uint32_t)(v5 >> 32); g_rev[2 * k + 2*5 + 1] = (uint32_t)v5;
        g_rev[2 * k + 2*6] = (uint32_t)(v6 >> 32); g_rev[2 * k + 2*6 + 1] = (uint32_t)v6;
        g_rev[2 * k + 2*7] = (uint32_t)(v7 >> 32); g_rev[2 * k + 2*7 + 1] = (uint32_t)v7;
        uint64_t ya0 = a0, yb0 = b0;
        uint64_t ya1 = a1, yb1 = b1;
        uint64_t ya2 = a2, yb2 = b2;
        uint64_t ya3 = a3, yb3 = b3;
        uint64_t ya4 = a4, yb4 = b4;
        uint64_t ya5 = a5, yb5 = b5;
        uint64_t ya6 = a6, yb6 = b6;
        uint64_t ya7 = a7, yb7 = b7;
        ya0 |= ya0 >> 1; yb0 |= yb0 >> 1;
        ya1 |= ya1 >> 1; yb1 |= yb1 >> 1;
        ya2 |= ya2 >> 1; yb2 |= yb2 >> 1;
        ya3 |= ya3 >> 1; yb3 |= yb3 >> 1;
        ya4 |= ya4 >> 1; yb4 |= yb4 >> 1;
        ya5 |= ya5 >> 1; yb5 |= yb5 >> 1;
        ya6 |= ya6 >> 1; yb6 |= yb6 >> 1;
        ya7 |= ya7 >> 1; yb7 |= yb7 >> 1;
        ya0 |= ya0 >> 2; yb0 |= yb0 >> 2;
        ya1 |= ya1 >> 2; yb1 |= yb1 >> 2;
        ya2 |= ya2 >> 2; yb2 |= yb2 >> 2;
        ya3 |= ya3 >> 2; yb3 |= yb3 >> 2;
        ya4 |= ya4 >> 2; yb4 |= yb4 >> 2;
        ya5 |= ya5 >> 2; yb5 |= yb5 >> 2;
        ya6 |= ya6 >> 2; yb6 |= yb6 >> 2;
        ya7 |= ya7 >> 2; yb7 |= yb7 >> 2;
        ya0 |= ya0 >> 4; yb0 |= yb0 >> 4;
        ya1 |= ya1 >> 4; yb1 |= yb1 >> 4;
        ya2 |= ya2 >> 4; yb2 |= yb2 >> 4;
        ya3 |= ya3 >> 4; yb3 |= yb3 >> 4;
        ya4 |= ya4 >> 4; yb4 |= yb4 >> 4;
        ya5 |= ya5 >> 4; yb5 |= yb5 >> 4;
        ya6 |= ya6 >> 4; yb6 |= yb6 >> 4;
        ya7 |= ya7 >> 4; yb7 |= yb7 >> 4;
        ya0 |= ya0 >> 8; yb0 |= yb0 >> 8;
        ya1 |= ya1 >> 8; yb1 |= yb1 >> 8;
        ya2 |= ya2 >> 8; yb2 |= yb2 >> 8;
        ya3 |= ya3 >> 8; yb3 |= yb3 >> 8;
        ya4 |= ya4 >> 8; yb4 |= yb4 >> 8;
        ya5 |= ya5 >> 8; yb5 |= yb5 >> 8;
        ya6 |= ya6 >> 8; yb6 |= yb6 >> 8;
        ya7 |= ya7 >> 8; yb7 |= yb7 >> 8;
        ya0 |= ya0 >> 16; yb0 |= yb0 >> 16;
        ya1 |= ya1 >> 16; yb1 |= yb1 >> 16;
        ya2 |= ya2 >> 16; yb2 |= yb2 >> 16;
        ya3 |= ya3 >> 16; yb3 |= yb3 >> 16;
        ya4 |= ya4 >> 16; yb4 |= yb4 >> 16;
        ya5 |= ya5 >> 16; yb5 |= yb5 >> 16;
        ya6 |= ya6 >> 16; yb6 |= yb6 >> 16;
        ya7 |= ya7 >> 16; yb7 |= yb7 >> 16;
        uint64_t y0 = (uint64_t)ap_pack_64_32((ap_word)ya0, (ap_word)yb0);
        uint64_t y1 = (uint64_t)ap_pack_64_32((ap_word)ya1, (ap_word)yb1);
        uint64_t y2 = (uint64_t)ap_pack_64_32((ap_word)ya2, (ap_word)yb2);
        uint64_t y3 = (uint64_t)ap_pack_64_32((ap_word)ya3, (ap_word)yb3);
        uint64_t y4 = (uint64_t)ap_pack_64_32((ap_word)ya4, (ap_word)yb4);
        uint64_t y5 = (uint64_t)ap_pack_64_32((ap_word)ya5, (ap_word)yb5);
        uint64_t y6 = (uint64_t)ap_pack_64_32((ap_word)ya6, (ap_word)yb6);
        uint64_t y7 = (uint64_t)ap_pack_64_32((ap_word)ya7, (ap_word)yb7);
        uint64_t q0 = y0 - ((y0 >> 1) & 0x5555555555555555ull);
        uint64_t q1 = y1 - ((y1 >> 1) & 0x5555555555555555ull);
        uint64_t q2 = y2 - ((y2 >> 1) & 0x5555555555555555ull);
        uint64_t q3 = y3 - ((y3 >> 1) & 0x5555555555555555ull);
        uint64_t q4 = y4 - ((y4 >> 1) & 0x5555555555555555ull);
        uint64_t q5 = y5 - ((y5 >> 1) & 0x5555555555555555ull);
        uint64_t q6 = y6 - ((y6 >> 1) & 0x5555555555555555ull);
        uint64_t q7 = y7 - ((y7 >> 1) & 0x5555555555555555ull);
        q0 = (q0 & 0x3333333333333333ull) + ((q0 >> 2) & 0x3333333333333333ull);
        q1 = (q1 & 0x3333333333333333ull) + ((q1 >> 2) & 0x3333333333333333ull);
        q2 = (q2 & 0x3333333333333333ull) + ((q2 >> 2) & 0x3333333333333333ull);
        q3 = (q3 & 0x3333333333333333ull) + ((q3 >> 2) & 0x3333333333333333ull);
        q4 = (q4 & 0x3333333333333333ull) + ((q4 >> 2) & 0x3333333333333333ull);
        q5 = (q5 & 0x3333333333333333ull) + ((q5 >> 2) & 0x3333333333333333ull);
        q6 = (q6 & 0x3333333333333333ull) + ((q6 >> 2) & 0x3333333333333333ull);
        q7 = (q7 & 0x3333333333333333ull) + ((q7 >> 2) & 0x3333333333333333ull);
        q0 = (q0 + (q0 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        q1 = (q1 + (q1 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        q2 = (q2 + (q2 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        q3 = (q3 + (q3 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        q4 = (q4 + (q4 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        q5 = (q5 + (q5 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        q6 = (q6 + (q6 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        q7 = (q7 + (q7 >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        g_clz[2 * k + 2*0] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q0, 0x0101010100000000ull)); g_clz[2 * k + 2*0 + 1] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q0, 0x0000000001010101ull));
        g_clz[2 * k + 2*1] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q1, 0x0101010100000000ull)); g_clz[2 * k + 2*1 + 1] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q1, 0x0000000001010101ull));
        g_clz[2 * k + 2*2] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q2, 0x0101010100000000ull)); g_clz[2 * k + 2*2 + 1] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q2, 0x0000000001010101ull));
        g_clz[2 * k + 2*3] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q3, 0x0101010100000000ull)); g_clz[2 * k + 2*3 + 1] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q3, 0x0000000001010101ull));
        g_clz[2 * k + 2*4] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q4, 0x0101010100000000ull)); g_clz[2 * k + 2*4 + 1] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q4, 0x0000000001010101ull));
        g_clz[2 * k + 2*5] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q5, 0x0101010100000000ull)); g_clz[2 * k + 2*5 + 1] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q5, 0x0000000001010101ull));
        g_clz[2 * k + 2*6] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q6, 0x0101010100000000ull)); g_clz[2 * k + 2*6 + 1] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q6, 0x0000000001010101ull));
        g_clz[2 * k + 2*7] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q7, 0x0101010100000000ull)); g_clz[2 * k + 2*7 + 1] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q7, 0x0000000001010101ull));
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
