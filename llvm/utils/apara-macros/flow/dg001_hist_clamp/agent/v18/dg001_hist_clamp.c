#include <apara_c.h>
/* Histogram of 1024 uint8 pixels into 37 buckets: bucket 0 = below g_lo, bucket 36 = above g_hi,
   buckets 1..35 split [g_lo, g_hi] evenly; also finds the fullest bucket. */
#include <stdint.h>

#define NPIX 1024
#define NB 37

uint8_t g_px[NPIX];
int32_t g_lo;
int32_t g_hi;

uint16_t g_hist[NB];
int32_t g_maxbin;
uint16_t g_ref[NB];
uint16_t g_vcount[256];
int32_t g_checksum;

int main(void)
{
    int32_t lo = g_lo;
    int32_t hi = g_hi;
    if (lo < 0)
        lo = 0;
    if (lo > 255)
        lo = 255;
    if (hi < 0)
        hi = 0;
    if (hi > 255)
        hi = 255;
    if (hi < lo) {
        int32_t t = lo;
        lo = hi;
        hi = t;
    }
    int32_t width = hi - lo + 1;

/* KERNEL BEGIN */
    int64_t M35 = 35 * ((((int64_t)1 << 22) + width - 1) / width);
    int64_t K = ((int64_t)1 << 22) - (int64_t)lo * M35;
    uint8_t lut[256];
    uint8_t h0[40];
    uint8_t h1[40];
    uint8_t h2[40];
    uint8_t h3[40];
    uint8_t h4[40];
    uint8_t h5[40];
    uint8_t h6[40];
    uint8_t h7[40];
    uint8_t h8[40];
    uint8_t h9[40];
    uint8_t h10[40];
    uint8_t h11[40];
    uint8_t h12[40];
    uint8_t h13[40];
    uint8_t h14[40];
    uint8_t h15[40];
    _Pragma("clang loop unroll_count(32)")
    for (int32_t v = 0; v < 256; v++) {
        int64_t q = (v * M35 + K) >> 22;
        q = ap_cmov_gt_i64(q - 36, 36, q);
        q = ap_cmov_lt_i64(q, 0, q);
        lut[v] = (uint8_t)q;
    }
    for (int32_t b = 0; b < 40; b++) {
        h0[b] = 0;
        h1[b] = 0;
        h2[b] = 0;
        h3[b] = 0;
        h4[b] = 0;
        h5[b] = 0;
        h6[b] = 0;
        h7[b] = 0;
        h8[b] = 0;
        h9[b] = 0;
        h10[b] = 0;
        h11[b] = 0;
        h12[b] = 0;
        h13[b] = 0;
        h14[b] = 0;
        h15[b] = 0;
    }
    for (int32_t i = 0; i < NPIX; i += 16) {
        ap_word w0 = ap_ld_be64(&g_px[i + 0]);
        ap_word w1 = ap_ld_be64(&g_px[i + 8]);
        uint32_t b0_0 = lut[ap_slice(w0, 63, 56)];
        uint32_t b0_1 = lut[ap_slice(w0, 55, 48)];
        uint32_t b0_2 = lut[ap_slice(w0, 47, 40)];
        uint32_t b0_3 = lut[ap_slice(w0, 39, 32)];
        uint32_t b0_4 = lut[ap_slice(w0, 31, 24)];
        uint32_t b0_5 = lut[ap_slice(w0, 23, 16)];
        uint32_t b0_6 = lut[ap_slice(w0, 15, 8)];
        uint32_t b0_7 = lut[ap_slice(w0, 7, 0)];
        uint32_t b1_0 = lut[ap_slice(w1, 63, 56)];
        uint32_t b1_1 = lut[ap_slice(w1, 55, 48)];
        uint32_t b1_2 = lut[ap_slice(w1, 47, 40)];
        uint32_t b1_3 = lut[ap_slice(w1, 39, 32)];
        uint32_t b1_4 = lut[ap_slice(w1, 31, 24)];
        uint32_t b1_5 = lut[ap_slice(w1, 23, 16)];
        uint32_t b1_6 = lut[ap_slice(w1, 15, 8)];
        uint32_t b1_7 = lut[ap_slice(w1, 7, 0)];
        h0[b0_0]++;
        h1[b0_1]++;
        h2[b0_2]++;
        h3[b0_3]++;
        h4[b0_4]++;
        h5[b0_5]++;
        h6[b0_6]++;
        h7[b0_7]++;
        h8[b1_0]++;
        h9[b1_1]++;
        h10[b1_2]++;
        h11[b1_3]++;
        h12[b1_4]++;
        h13[b1_5]++;
        h14[b1_6]++;
        h15[b1_7]++;
    }
    int64_t c0 = h0[0]+h1[0]+h2[0]+h3[0]+h4[0]+h5[0]+h6[0]+h7[0]+h8[0]+h9[0]+h10[0]+h11[0]+h12[0]+h13[0]+h14[0]+h15[0];
    g_hist[0] = (uint16_t)c0;
    int64_t m0 = (c0 << 6) + 63;
    int64_t c1 = h0[1]+h1[1]+h2[1]+h3[1]+h4[1]+h5[1]+h6[1]+h7[1]+h8[1]+h9[1]+h10[1]+h11[1]+h12[1]+h13[1]+h14[1]+h15[1];
    g_hist[1] = (uint16_t)c1;
    int64_t m1 = (c1 << 6) + 62;
    int64_t c2 = h0[2]+h1[2]+h2[2]+h3[2]+h4[2]+h5[2]+h6[2]+h7[2]+h8[2]+h9[2]+h10[2]+h11[2]+h12[2]+h13[2]+h14[2]+h15[2];
    g_hist[2] = (uint16_t)c2;
    int64_t m2 = (c2 << 6) + 61;
    int64_t c3 = h0[3]+h1[3]+h2[3]+h3[3]+h4[3]+h5[3]+h6[3]+h7[3]+h8[3]+h9[3]+h10[3]+h11[3]+h12[3]+h13[3]+h14[3]+h15[3];
    g_hist[3] = (uint16_t)c3;
    int64_t m3 = (c3 << 6) + 60;
    int64_t c4 = h0[4]+h1[4]+h2[4]+h3[4]+h4[4]+h5[4]+h6[4]+h7[4]+h8[4]+h9[4]+h10[4]+h11[4]+h12[4]+h13[4]+h14[4]+h15[4];
    g_hist[4] = (uint16_t)c4;
    int64_t m4 = (c4 << 6) + 59;
    int64_t c5 = h0[5]+h1[5]+h2[5]+h3[5]+h4[5]+h5[5]+h6[5]+h7[5]+h8[5]+h9[5]+h10[5]+h11[5]+h12[5]+h13[5]+h14[5]+h15[5];
    g_hist[5] = (uint16_t)c5;
    int64_t m5 = (c5 << 6) + 58;
    int64_t c6 = h0[6]+h1[6]+h2[6]+h3[6]+h4[6]+h5[6]+h6[6]+h7[6]+h8[6]+h9[6]+h10[6]+h11[6]+h12[6]+h13[6]+h14[6]+h15[6];
    g_hist[6] = (uint16_t)c6;
    int64_t m6 = (c6 << 6) + 57;
    int64_t c7 = h0[7]+h1[7]+h2[7]+h3[7]+h4[7]+h5[7]+h6[7]+h7[7]+h8[7]+h9[7]+h10[7]+h11[7]+h12[7]+h13[7]+h14[7]+h15[7];
    g_hist[7] = (uint16_t)c7;
    int64_t m7 = (c7 << 6) + 56;
    int64_t c8 = h0[8]+h1[8]+h2[8]+h3[8]+h4[8]+h5[8]+h6[8]+h7[8]+h8[8]+h9[8]+h10[8]+h11[8]+h12[8]+h13[8]+h14[8]+h15[8];
    g_hist[8] = (uint16_t)c8;
    int64_t m8 = (c8 << 6) + 55;
    int64_t c9 = h0[9]+h1[9]+h2[9]+h3[9]+h4[9]+h5[9]+h6[9]+h7[9]+h8[9]+h9[9]+h10[9]+h11[9]+h12[9]+h13[9]+h14[9]+h15[9];
    g_hist[9] = (uint16_t)c9;
    int64_t m9 = (c9 << 6) + 54;
    int64_t c10 = h0[10]+h1[10]+h2[10]+h3[10]+h4[10]+h5[10]+h6[10]+h7[10]+h8[10]+h9[10]+h10[10]+h11[10]+h12[10]+h13[10]+h14[10]+h15[10];
    g_hist[10] = (uint16_t)c10;
    int64_t m10 = (c10 << 6) + 53;
    int64_t c11 = h0[11]+h1[11]+h2[11]+h3[11]+h4[11]+h5[11]+h6[11]+h7[11]+h8[11]+h9[11]+h10[11]+h11[11]+h12[11]+h13[11]+h14[11]+h15[11];
    g_hist[11] = (uint16_t)c11;
    int64_t m11 = (c11 << 6) + 52;
    int64_t c12 = h0[12]+h1[12]+h2[12]+h3[12]+h4[12]+h5[12]+h6[12]+h7[12]+h8[12]+h9[12]+h10[12]+h11[12]+h12[12]+h13[12]+h14[12]+h15[12];
    g_hist[12] = (uint16_t)c12;
    int64_t m12 = (c12 << 6) + 51;
    int64_t c13 = h0[13]+h1[13]+h2[13]+h3[13]+h4[13]+h5[13]+h6[13]+h7[13]+h8[13]+h9[13]+h10[13]+h11[13]+h12[13]+h13[13]+h14[13]+h15[13];
    g_hist[13] = (uint16_t)c13;
    int64_t m13 = (c13 << 6) + 50;
    int64_t c14 = h0[14]+h1[14]+h2[14]+h3[14]+h4[14]+h5[14]+h6[14]+h7[14]+h8[14]+h9[14]+h10[14]+h11[14]+h12[14]+h13[14]+h14[14]+h15[14];
    g_hist[14] = (uint16_t)c14;
    int64_t m14 = (c14 << 6) + 49;
    int64_t c15 = h0[15]+h1[15]+h2[15]+h3[15]+h4[15]+h5[15]+h6[15]+h7[15]+h8[15]+h9[15]+h10[15]+h11[15]+h12[15]+h13[15]+h14[15]+h15[15];
    g_hist[15] = (uint16_t)c15;
    int64_t m15 = (c15 << 6) + 48;
    int64_t c16 = h0[16]+h1[16]+h2[16]+h3[16]+h4[16]+h5[16]+h6[16]+h7[16]+h8[16]+h9[16]+h10[16]+h11[16]+h12[16]+h13[16]+h14[16]+h15[16];
    g_hist[16] = (uint16_t)c16;
    int64_t m16 = (c16 << 6) + 47;
    int64_t c17 = h0[17]+h1[17]+h2[17]+h3[17]+h4[17]+h5[17]+h6[17]+h7[17]+h8[17]+h9[17]+h10[17]+h11[17]+h12[17]+h13[17]+h14[17]+h15[17];
    g_hist[17] = (uint16_t)c17;
    int64_t m17 = (c17 << 6) + 46;
    int64_t c18 = h0[18]+h1[18]+h2[18]+h3[18]+h4[18]+h5[18]+h6[18]+h7[18]+h8[18]+h9[18]+h10[18]+h11[18]+h12[18]+h13[18]+h14[18]+h15[18];
    g_hist[18] = (uint16_t)c18;
    int64_t m18 = (c18 << 6) + 45;
    int64_t c19 = h0[19]+h1[19]+h2[19]+h3[19]+h4[19]+h5[19]+h6[19]+h7[19]+h8[19]+h9[19]+h10[19]+h11[19]+h12[19]+h13[19]+h14[19]+h15[19];
    g_hist[19] = (uint16_t)c19;
    int64_t m19 = (c19 << 6) + 44;
    int64_t c20 = h0[20]+h1[20]+h2[20]+h3[20]+h4[20]+h5[20]+h6[20]+h7[20]+h8[20]+h9[20]+h10[20]+h11[20]+h12[20]+h13[20]+h14[20]+h15[20];
    g_hist[20] = (uint16_t)c20;
    int64_t m20 = (c20 << 6) + 43;
    int64_t c21 = h0[21]+h1[21]+h2[21]+h3[21]+h4[21]+h5[21]+h6[21]+h7[21]+h8[21]+h9[21]+h10[21]+h11[21]+h12[21]+h13[21]+h14[21]+h15[21];
    g_hist[21] = (uint16_t)c21;
    int64_t m21 = (c21 << 6) + 42;
    int64_t c22 = h0[22]+h1[22]+h2[22]+h3[22]+h4[22]+h5[22]+h6[22]+h7[22]+h8[22]+h9[22]+h10[22]+h11[22]+h12[22]+h13[22]+h14[22]+h15[22];
    g_hist[22] = (uint16_t)c22;
    int64_t m22 = (c22 << 6) + 41;
    int64_t c23 = h0[23]+h1[23]+h2[23]+h3[23]+h4[23]+h5[23]+h6[23]+h7[23]+h8[23]+h9[23]+h10[23]+h11[23]+h12[23]+h13[23]+h14[23]+h15[23];
    g_hist[23] = (uint16_t)c23;
    int64_t m23 = (c23 << 6) + 40;
    int64_t c24 = h0[24]+h1[24]+h2[24]+h3[24]+h4[24]+h5[24]+h6[24]+h7[24]+h8[24]+h9[24]+h10[24]+h11[24]+h12[24]+h13[24]+h14[24]+h15[24];
    g_hist[24] = (uint16_t)c24;
    int64_t m24 = (c24 << 6) + 39;
    int64_t c25 = h0[25]+h1[25]+h2[25]+h3[25]+h4[25]+h5[25]+h6[25]+h7[25]+h8[25]+h9[25]+h10[25]+h11[25]+h12[25]+h13[25]+h14[25]+h15[25];
    g_hist[25] = (uint16_t)c25;
    int64_t m25 = (c25 << 6) + 38;
    int64_t c26 = h0[26]+h1[26]+h2[26]+h3[26]+h4[26]+h5[26]+h6[26]+h7[26]+h8[26]+h9[26]+h10[26]+h11[26]+h12[26]+h13[26]+h14[26]+h15[26];
    g_hist[26] = (uint16_t)c26;
    int64_t m26 = (c26 << 6) + 37;
    int64_t c27 = h0[27]+h1[27]+h2[27]+h3[27]+h4[27]+h5[27]+h6[27]+h7[27]+h8[27]+h9[27]+h10[27]+h11[27]+h12[27]+h13[27]+h14[27]+h15[27];
    g_hist[27] = (uint16_t)c27;
    int64_t m27 = (c27 << 6) + 36;
    int64_t c28 = h0[28]+h1[28]+h2[28]+h3[28]+h4[28]+h5[28]+h6[28]+h7[28]+h8[28]+h9[28]+h10[28]+h11[28]+h12[28]+h13[28]+h14[28]+h15[28];
    g_hist[28] = (uint16_t)c28;
    int64_t m28 = (c28 << 6) + 35;
    int64_t c29 = h0[29]+h1[29]+h2[29]+h3[29]+h4[29]+h5[29]+h6[29]+h7[29]+h8[29]+h9[29]+h10[29]+h11[29]+h12[29]+h13[29]+h14[29]+h15[29];
    g_hist[29] = (uint16_t)c29;
    int64_t m29 = (c29 << 6) + 34;
    int64_t c30 = h0[30]+h1[30]+h2[30]+h3[30]+h4[30]+h5[30]+h6[30]+h7[30]+h8[30]+h9[30]+h10[30]+h11[30]+h12[30]+h13[30]+h14[30]+h15[30];
    g_hist[30] = (uint16_t)c30;
    int64_t m30 = (c30 << 6) + 33;
    int64_t c31 = h0[31]+h1[31]+h2[31]+h3[31]+h4[31]+h5[31]+h6[31]+h7[31]+h8[31]+h9[31]+h10[31]+h11[31]+h12[31]+h13[31]+h14[31]+h15[31];
    g_hist[31] = (uint16_t)c31;
    int64_t m31 = (c31 << 6) + 32;
    int64_t c32 = h0[32]+h1[32]+h2[32]+h3[32]+h4[32]+h5[32]+h6[32]+h7[32]+h8[32]+h9[32]+h10[32]+h11[32]+h12[32]+h13[32]+h14[32]+h15[32];
    g_hist[32] = (uint16_t)c32;
    int64_t m32 = (c32 << 6) + 31;
    int64_t c33 = h0[33]+h1[33]+h2[33]+h3[33]+h4[33]+h5[33]+h6[33]+h7[33]+h8[33]+h9[33]+h10[33]+h11[33]+h12[33]+h13[33]+h14[33]+h15[33];
    g_hist[33] = (uint16_t)c33;
    int64_t m33 = (c33 << 6) + 30;
    int64_t c34 = h0[34]+h1[34]+h2[34]+h3[34]+h4[34]+h5[34]+h6[34]+h7[34]+h8[34]+h9[34]+h10[34]+h11[34]+h12[34]+h13[34]+h14[34]+h15[34];
    g_hist[34] = (uint16_t)c34;
    int64_t m34 = (c34 << 6) + 29;
    int64_t c35 = h0[35]+h1[35]+h2[35]+h3[35]+h4[35]+h5[35]+h6[35]+h7[35]+h8[35]+h9[35]+h10[35]+h11[35]+h12[35]+h13[35]+h14[35]+h15[35];
    g_hist[35] = (uint16_t)c35;
    int64_t m35 = (c35 << 6) + 28;
    int64_t c36 = h0[36]+h1[36]+h2[36]+h3[36]+h4[36]+h5[36]+h6[36]+h7[36]+h8[36]+h9[36]+h10[36]+h11[36]+h12[36]+h13[36]+h14[36]+h15[36];
    g_hist[36] = (uint16_t)c36;
    int64_t m36 = (c36 << 6) + 27;
    int64_t t0 = ap_cmov_gt_i64(m0 - m1, m0, m1);
    int64_t t1 = ap_cmov_gt_i64(m2 - m3, m2, m3);
    int64_t t2 = ap_cmov_gt_i64(m4 - m5, m4, m5);
    int64_t t3 = ap_cmov_gt_i64(m6 - m7, m6, m7);
    int64_t t4 = ap_cmov_gt_i64(m8 - m9, m8, m9);
    int64_t t5 = ap_cmov_gt_i64(m10 - m11, m10, m11);
    int64_t t6 = ap_cmov_gt_i64(m12 - m13, m12, m13);
    int64_t t7 = ap_cmov_gt_i64(m14 - m15, m14, m15);
    int64_t t8 = ap_cmov_gt_i64(m16 - m17, m16, m17);
    int64_t t9 = ap_cmov_gt_i64(m18 - m19, m18, m19);
    int64_t t10 = ap_cmov_gt_i64(m20 - m21, m20, m21);
    int64_t t11 = ap_cmov_gt_i64(m22 - m23, m22, m23);
    int64_t t12 = ap_cmov_gt_i64(m24 - m25, m24, m25);
    int64_t t13 = ap_cmov_gt_i64(m26 - m27, m26, m27);
    int64_t t14 = ap_cmov_gt_i64(m28 - m29, m28, m29);
    int64_t t15 = ap_cmov_gt_i64(m30 - m31, m30, m31);
    int64_t t16 = ap_cmov_gt_i64(m32 - m33, m32, m33);
    int64_t t17 = ap_cmov_gt_i64(m34 - m35, m34, m35);
    int64_t t18 = ap_cmov_gt_i64(t0 - t1, t0, t1);
    int64_t t19 = ap_cmov_gt_i64(t2 - t3, t2, t3);
    int64_t t20 = ap_cmov_gt_i64(t4 - t5, t4, t5);
    int64_t t21 = ap_cmov_gt_i64(t6 - t7, t6, t7);
    int64_t t22 = ap_cmov_gt_i64(t8 - t9, t8, t9);
    int64_t t23 = ap_cmov_gt_i64(t10 - t11, t10, t11);
    int64_t t24 = ap_cmov_gt_i64(t12 - t13, t12, t13);
    int64_t t25 = ap_cmov_gt_i64(t14 - t15, t14, t15);
    int64_t t26 = ap_cmov_gt_i64(t16 - t17, t16, t17);
    int64_t t27 = ap_cmov_gt_i64(t18 - t19, t18, t19);
    int64_t t28 = ap_cmov_gt_i64(t20 - t21, t20, t21);
    int64_t t29 = ap_cmov_gt_i64(t22 - t23, t22, t23);
    int64_t t30 = ap_cmov_gt_i64(t24 - t25, t24, t25);
    int64_t t31 = ap_cmov_gt_i64(t26 - m36, t26, m36);
    int64_t t32 = ap_cmov_gt_i64(t27 - t28, t27, t28);
    int64_t t33 = ap_cmov_gt_i64(t29 - t30, t29, t30);
    int64_t t34 = ap_cmov_gt_i64(t32 - t33, t32, t33);
    int64_t t35 = ap_cmov_gt_i64(t34 - t31, t34, t31);
    g_maxbin = (int32_t)(63 - (t35 & 63));
/* KERNEL END */

    /* reference: count each value first, then map values to buckets by stepping */
    for (int32_t v = 0; v < 256; v++)
        g_vcount[v] = 0;
    int32_t k = NPIX;
    while (k > 0) {
        k--;
        g_vcount[g_px[k]]++;
    }
    for (int32_t b = 0; b < NB; b++)
        g_ref[b] = 0;
    for (int32_t v = 255; v >= 0; v--) {
        int32_t b;
        if (v < lo) {
            b = 0;
        } else if (v > hi) {
            b = NB - 1;
        } else {
            int32_t scaled = (v - lo) * (NB - 2);
            int32_t s = 0;
            while ((s + 1) * width <= scaled)
                s++;
            b = s + 1;
        }
        g_ref[b] = (uint16_t)(g_ref[b] + g_vcount[v]);
    }
    int32_t rbest = NB - 1;
    for (int32_t b = NB - 2; b >= 0; b--)
        if (g_ref[b] >= g_ref[rbest])
            rbest = b;

    uint32_t cs = 0;
    for (int32_t b = 0; b < NB; b++) {
        if (g_hist[b] != g_ref[b])
            return 1;
        cs = cs * 131u + g_hist[b];
    }
    if (g_maxbin != rbest)
        return 2;
    cs += (uint32_t)g_maxbin;
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    return 0;
}
