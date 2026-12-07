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
    int64_t M4 = 4 * M35;
    int64_t z0 = K, z1 = K + M35, z2 = K + 2 * M35, z3 = K + 3 * M35;
    for (int32_t v = 0; v < 256; v += 16) {
        { int64_t q = z0 >> 22; z0 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 0] = (uint8_t)q; }
        { int64_t q = z1 >> 22; z1 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 1] = (uint8_t)q; }
        { int64_t q = z2 >> 22; z2 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 2] = (uint8_t)q; }
        { int64_t q = z3 >> 22; z3 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 3] = (uint8_t)q; }
        { int64_t q = z0 >> 22; z0 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 4] = (uint8_t)q; }
        { int64_t q = z1 >> 22; z1 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 5] = (uint8_t)q; }
        { int64_t q = z2 >> 22; z2 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 6] = (uint8_t)q; }
        { int64_t q = z3 >> 22; z3 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 7] = (uint8_t)q; }
        { int64_t q = z0 >> 22; z0 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 8] = (uint8_t)q; }
        { int64_t q = z1 >> 22; z1 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 9] = (uint8_t)q; }
        { int64_t q = z2 >> 22; z2 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 10] = (uint8_t)q; }
        { int64_t q = z3 >> 22; z3 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 11] = (uint8_t)q; }
        { int64_t q = z0 >> 22; z0 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 12] = (uint8_t)q; }
        { int64_t q = z1 >> 22; z1 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 13] = (uint8_t)q; }
        { int64_t q = z2 >> 22; z2 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 14] = (uint8_t)q; }
        { int64_t q = z3 >> 22; z3 += M4;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          lut[v + 15] = (uint8_t)q; }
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
    }
    _Pragma("clang loop unroll_count(4)")
    for (int32_t i = 0; i < NPIX; i += 8) {
        ap_word w = ap_ld_be64(&g_px[i]);
        h0[lut[ap_slice(w, 63, 56)]]++;
        h1[lut[ap_slice(w, 55, 48)]]++;
        h2[lut[ap_slice(w, 47, 40)]]++;
        h3[lut[ap_slice(w, 39, 32)]]++;
        h4[lut[ap_slice(w, 31, 24)]]++;
        h5[lut[ap_slice(w, 23, 16)]]++;
        h6[lut[ap_slice(w, 15, 8)]]++;
        h7[lut[ap_slice(w, 7, 0)]]++;
    }
    int64_t c0 = h0[0]+h1[0]+h2[0]+h3[0]+h4[0]+h5[0]+h6[0]+h7[0];
    g_hist[0] = (uint16_t)c0;
    int64_t m0 = (c0 << 6) + 63;
    int64_t c1 = h0[1]+h1[1]+h2[1]+h3[1]+h4[1]+h5[1]+h6[1]+h7[1];
    g_hist[1] = (uint16_t)c1;
    int64_t m1 = (c1 << 6) + 62;
    int64_t c2 = h0[2]+h1[2]+h2[2]+h3[2]+h4[2]+h5[2]+h6[2]+h7[2];
    g_hist[2] = (uint16_t)c2;
    int64_t m2 = (c2 << 6) + 61;
    int64_t c3 = h0[3]+h1[3]+h2[3]+h3[3]+h4[3]+h5[3]+h6[3]+h7[3];
    g_hist[3] = (uint16_t)c3;
    int64_t m3 = (c3 << 6) + 60;
    int64_t c4 = h0[4]+h1[4]+h2[4]+h3[4]+h4[4]+h5[4]+h6[4]+h7[4];
    g_hist[4] = (uint16_t)c4;
    int64_t m4 = (c4 << 6) + 59;
    int64_t c5 = h0[5]+h1[5]+h2[5]+h3[5]+h4[5]+h5[5]+h6[5]+h7[5];
    g_hist[5] = (uint16_t)c5;
    int64_t m5 = (c5 << 6) + 58;
    int64_t c6 = h0[6]+h1[6]+h2[6]+h3[6]+h4[6]+h5[6]+h6[6]+h7[6];
    g_hist[6] = (uint16_t)c6;
    int64_t m6 = (c6 << 6) + 57;
    int64_t c7 = h0[7]+h1[7]+h2[7]+h3[7]+h4[7]+h5[7]+h6[7]+h7[7];
    g_hist[7] = (uint16_t)c7;
    int64_t m7 = (c7 << 6) + 56;
    int64_t c8 = h0[8]+h1[8]+h2[8]+h3[8]+h4[8]+h5[8]+h6[8]+h7[8];
    g_hist[8] = (uint16_t)c8;
    int64_t m8 = (c8 << 6) + 55;
    int64_t c9 = h0[9]+h1[9]+h2[9]+h3[9]+h4[9]+h5[9]+h6[9]+h7[9];
    g_hist[9] = (uint16_t)c9;
    int64_t m9 = (c9 << 6) + 54;
    int64_t c10 = h0[10]+h1[10]+h2[10]+h3[10]+h4[10]+h5[10]+h6[10]+h7[10];
    g_hist[10] = (uint16_t)c10;
    int64_t m10 = (c10 << 6) + 53;
    int64_t c11 = h0[11]+h1[11]+h2[11]+h3[11]+h4[11]+h5[11]+h6[11]+h7[11];
    g_hist[11] = (uint16_t)c11;
    int64_t m11 = (c11 << 6) + 52;
    int64_t c12 = h0[12]+h1[12]+h2[12]+h3[12]+h4[12]+h5[12]+h6[12]+h7[12];
    g_hist[12] = (uint16_t)c12;
    int64_t m12 = (c12 << 6) + 51;
    int64_t c13 = h0[13]+h1[13]+h2[13]+h3[13]+h4[13]+h5[13]+h6[13]+h7[13];
    g_hist[13] = (uint16_t)c13;
    int64_t m13 = (c13 << 6) + 50;
    int64_t c14 = h0[14]+h1[14]+h2[14]+h3[14]+h4[14]+h5[14]+h6[14]+h7[14];
    g_hist[14] = (uint16_t)c14;
    int64_t m14 = (c14 << 6) + 49;
    int64_t c15 = h0[15]+h1[15]+h2[15]+h3[15]+h4[15]+h5[15]+h6[15]+h7[15];
    g_hist[15] = (uint16_t)c15;
    int64_t m15 = (c15 << 6) + 48;
    int64_t c16 = h0[16]+h1[16]+h2[16]+h3[16]+h4[16]+h5[16]+h6[16]+h7[16];
    g_hist[16] = (uint16_t)c16;
    int64_t m16 = (c16 << 6) + 47;
    int64_t c17 = h0[17]+h1[17]+h2[17]+h3[17]+h4[17]+h5[17]+h6[17]+h7[17];
    g_hist[17] = (uint16_t)c17;
    int64_t m17 = (c17 << 6) + 46;
    int64_t c18 = h0[18]+h1[18]+h2[18]+h3[18]+h4[18]+h5[18]+h6[18]+h7[18];
    g_hist[18] = (uint16_t)c18;
    int64_t m18 = (c18 << 6) + 45;
    int64_t c19 = h0[19]+h1[19]+h2[19]+h3[19]+h4[19]+h5[19]+h6[19]+h7[19];
    g_hist[19] = (uint16_t)c19;
    int64_t m19 = (c19 << 6) + 44;
    int64_t c20 = h0[20]+h1[20]+h2[20]+h3[20]+h4[20]+h5[20]+h6[20]+h7[20];
    g_hist[20] = (uint16_t)c20;
    int64_t m20 = (c20 << 6) + 43;
    int64_t c21 = h0[21]+h1[21]+h2[21]+h3[21]+h4[21]+h5[21]+h6[21]+h7[21];
    g_hist[21] = (uint16_t)c21;
    int64_t m21 = (c21 << 6) + 42;
    int64_t c22 = h0[22]+h1[22]+h2[22]+h3[22]+h4[22]+h5[22]+h6[22]+h7[22];
    g_hist[22] = (uint16_t)c22;
    int64_t m22 = (c22 << 6) + 41;
    int64_t c23 = h0[23]+h1[23]+h2[23]+h3[23]+h4[23]+h5[23]+h6[23]+h7[23];
    g_hist[23] = (uint16_t)c23;
    int64_t m23 = (c23 << 6) + 40;
    int64_t c24 = h0[24]+h1[24]+h2[24]+h3[24]+h4[24]+h5[24]+h6[24]+h7[24];
    g_hist[24] = (uint16_t)c24;
    int64_t m24 = (c24 << 6) + 39;
    int64_t c25 = h0[25]+h1[25]+h2[25]+h3[25]+h4[25]+h5[25]+h6[25]+h7[25];
    g_hist[25] = (uint16_t)c25;
    int64_t m25 = (c25 << 6) + 38;
    int64_t c26 = h0[26]+h1[26]+h2[26]+h3[26]+h4[26]+h5[26]+h6[26]+h7[26];
    g_hist[26] = (uint16_t)c26;
    int64_t m26 = (c26 << 6) + 37;
    int64_t c27 = h0[27]+h1[27]+h2[27]+h3[27]+h4[27]+h5[27]+h6[27]+h7[27];
    g_hist[27] = (uint16_t)c27;
    int64_t m27 = (c27 << 6) + 36;
    int64_t c28 = h0[28]+h1[28]+h2[28]+h3[28]+h4[28]+h5[28]+h6[28]+h7[28];
    g_hist[28] = (uint16_t)c28;
    int64_t m28 = (c28 << 6) + 35;
    int64_t c29 = h0[29]+h1[29]+h2[29]+h3[29]+h4[29]+h5[29]+h6[29]+h7[29];
    g_hist[29] = (uint16_t)c29;
    int64_t m29 = (c29 << 6) + 34;
    int64_t c30 = h0[30]+h1[30]+h2[30]+h3[30]+h4[30]+h5[30]+h6[30]+h7[30];
    g_hist[30] = (uint16_t)c30;
    int64_t m30 = (c30 << 6) + 33;
    int64_t c31 = h0[31]+h1[31]+h2[31]+h3[31]+h4[31]+h5[31]+h6[31]+h7[31];
    g_hist[31] = (uint16_t)c31;
    int64_t m31 = (c31 << 6) + 32;
    int64_t c32 = h0[32]+h1[32]+h2[32]+h3[32]+h4[32]+h5[32]+h6[32]+h7[32];
    g_hist[32] = (uint16_t)c32;
    int64_t m32 = (c32 << 6) + 31;
    int64_t c33 = h0[33]+h1[33]+h2[33]+h3[33]+h4[33]+h5[33]+h6[33]+h7[33];
    g_hist[33] = (uint16_t)c33;
    int64_t m33 = (c33 << 6) + 30;
    int64_t c34 = h0[34]+h1[34]+h2[34]+h3[34]+h4[34]+h5[34]+h6[34]+h7[34];
    g_hist[34] = (uint16_t)c34;
    int64_t m34 = (c34 << 6) + 29;
    int64_t c35 = h0[35]+h1[35]+h2[35]+h3[35]+h4[35]+h5[35]+h6[35]+h7[35];
    g_hist[35] = (uint16_t)c35;
    int64_t m35 = (c35 << 6) + 28;
    int64_t c36 = h0[36]+h1[36]+h2[36]+h3[36]+h4[36]+h5[36]+h6[36]+h7[36];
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
