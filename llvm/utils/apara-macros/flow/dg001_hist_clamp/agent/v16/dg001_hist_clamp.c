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
    uint8_t hA[160];
    uint8_t hB[160];
    _Pragma("clang loop unroll_count(32)")
    for (int32_t v = 0; v < 256; v++) {
        int64_t q = (v * M35 + K) >> 22;
        q = ap_cmov_gt_i64(q - 36, 36, q);
        q = ap_cmov_lt_i64(q, 0, q);
        lut[v] = (uint8_t)(q << 2);
    }
    for (int32_t b = 0; b < 160; b++) {
        hA[b] = 0;
        hB[b] = 0;
    }
    for (int32_t i = 0; i < NPIX; i += 16) {
        ap_word w0 = ap_ld_be64(&g_px[i + 0]);
        ap_word w1 = ap_ld_be64(&g_px[i + 8]);
        hA[lut[ap_slice(w0, 63, 56)] + 0]++;
        hA[lut[ap_slice(w0, 55, 48)] + 1]++;
        hA[lut[ap_slice(w0, 47, 40)] + 2]++;
        hA[lut[ap_slice(w0, 39, 32)] + 3]++;
        hB[lut[ap_slice(w0, 31, 24)] + 0]++;
        hB[lut[ap_slice(w0, 23, 16)] + 1]++;
        hB[lut[ap_slice(w0, 15, 8)] + 2]++;
        hB[lut[ap_slice(w0, 7, 0)] + 3]++;
        hA[lut[ap_slice(w1, 63, 56)] + 0]++;
        hA[lut[ap_slice(w1, 55, 48)] + 1]++;
        hA[lut[ap_slice(w1, 47, 40)] + 2]++;
        hA[lut[ap_slice(w1, 39, 32)] + 3]++;
        hB[lut[ap_slice(w1, 31, 24)] + 0]++;
        hB[lut[ap_slice(w1, 23, 16)] + 1]++;
        hB[lut[ap_slice(w1, 15, 8)] + 2]++;
        hB[lut[ap_slice(w1, 7, 0)] + 3]++;
    }
    int64_t c0 = hA[0]+hB[0]+hA[1]+hB[1]+hA[2]+hB[2]+hA[3]+hB[3];
    g_hist[0] = (uint16_t)c0;
    int64_t m0 = (c0 << 6) + 63;
    int64_t c1 = hA[4]+hB[4]+hA[5]+hB[5]+hA[6]+hB[6]+hA[7]+hB[7];
    g_hist[1] = (uint16_t)c1;
    int64_t m1 = (c1 << 6) + 62;
    int64_t c2 = hA[8]+hB[8]+hA[9]+hB[9]+hA[10]+hB[10]+hA[11]+hB[11];
    g_hist[2] = (uint16_t)c2;
    int64_t m2 = (c2 << 6) + 61;
    int64_t c3 = hA[12]+hB[12]+hA[13]+hB[13]+hA[14]+hB[14]+hA[15]+hB[15];
    g_hist[3] = (uint16_t)c3;
    int64_t m3 = (c3 << 6) + 60;
    int64_t c4 = hA[16]+hB[16]+hA[17]+hB[17]+hA[18]+hB[18]+hA[19]+hB[19];
    g_hist[4] = (uint16_t)c4;
    int64_t m4 = (c4 << 6) + 59;
    int64_t c5 = hA[20]+hB[20]+hA[21]+hB[21]+hA[22]+hB[22]+hA[23]+hB[23];
    g_hist[5] = (uint16_t)c5;
    int64_t m5 = (c5 << 6) + 58;
    int64_t c6 = hA[24]+hB[24]+hA[25]+hB[25]+hA[26]+hB[26]+hA[27]+hB[27];
    g_hist[6] = (uint16_t)c6;
    int64_t m6 = (c6 << 6) + 57;
    int64_t c7 = hA[28]+hB[28]+hA[29]+hB[29]+hA[30]+hB[30]+hA[31]+hB[31];
    g_hist[7] = (uint16_t)c7;
    int64_t m7 = (c7 << 6) + 56;
    int64_t c8 = hA[32]+hB[32]+hA[33]+hB[33]+hA[34]+hB[34]+hA[35]+hB[35];
    g_hist[8] = (uint16_t)c8;
    int64_t m8 = (c8 << 6) + 55;
    int64_t c9 = hA[36]+hB[36]+hA[37]+hB[37]+hA[38]+hB[38]+hA[39]+hB[39];
    g_hist[9] = (uint16_t)c9;
    int64_t m9 = (c9 << 6) + 54;
    int64_t c10 = hA[40]+hB[40]+hA[41]+hB[41]+hA[42]+hB[42]+hA[43]+hB[43];
    g_hist[10] = (uint16_t)c10;
    int64_t m10 = (c10 << 6) + 53;
    int64_t c11 = hA[44]+hB[44]+hA[45]+hB[45]+hA[46]+hB[46]+hA[47]+hB[47];
    g_hist[11] = (uint16_t)c11;
    int64_t m11 = (c11 << 6) + 52;
    int64_t c12 = hA[48]+hB[48]+hA[49]+hB[49]+hA[50]+hB[50]+hA[51]+hB[51];
    g_hist[12] = (uint16_t)c12;
    int64_t m12 = (c12 << 6) + 51;
    int64_t c13 = hA[52]+hB[52]+hA[53]+hB[53]+hA[54]+hB[54]+hA[55]+hB[55];
    g_hist[13] = (uint16_t)c13;
    int64_t m13 = (c13 << 6) + 50;
    int64_t c14 = hA[56]+hB[56]+hA[57]+hB[57]+hA[58]+hB[58]+hA[59]+hB[59];
    g_hist[14] = (uint16_t)c14;
    int64_t m14 = (c14 << 6) + 49;
    int64_t c15 = hA[60]+hB[60]+hA[61]+hB[61]+hA[62]+hB[62]+hA[63]+hB[63];
    g_hist[15] = (uint16_t)c15;
    int64_t m15 = (c15 << 6) + 48;
    int64_t c16 = hA[64]+hB[64]+hA[65]+hB[65]+hA[66]+hB[66]+hA[67]+hB[67];
    g_hist[16] = (uint16_t)c16;
    int64_t m16 = (c16 << 6) + 47;
    int64_t c17 = hA[68]+hB[68]+hA[69]+hB[69]+hA[70]+hB[70]+hA[71]+hB[71];
    g_hist[17] = (uint16_t)c17;
    int64_t m17 = (c17 << 6) + 46;
    int64_t c18 = hA[72]+hB[72]+hA[73]+hB[73]+hA[74]+hB[74]+hA[75]+hB[75];
    g_hist[18] = (uint16_t)c18;
    int64_t m18 = (c18 << 6) + 45;
    int64_t c19 = hA[76]+hB[76]+hA[77]+hB[77]+hA[78]+hB[78]+hA[79]+hB[79];
    g_hist[19] = (uint16_t)c19;
    int64_t m19 = (c19 << 6) + 44;
    int64_t c20 = hA[80]+hB[80]+hA[81]+hB[81]+hA[82]+hB[82]+hA[83]+hB[83];
    g_hist[20] = (uint16_t)c20;
    int64_t m20 = (c20 << 6) + 43;
    int64_t c21 = hA[84]+hB[84]+hA[85]+hB[85]+hA[86]+hB[86]+hA[87]+hB[87];
    g_hist[21] = (uint16_t)c21;
    int64_t m21 = (c21 << 6) + 42;
    int64_t c22 = hA[88]+hB[88]+hA[89]+hB[89]+hA[90]+hB[90]+hA[91]+hB[91];
    g_hist[22] = (uint16_t)c22;
    int64_t m22 = (c22 << 6) + 41;
    int64_t c23 = hA[92]+hB[92]+hA[93]+hB[93]+hA[94]+hB[94]+hA[95]+hB[95];
    g_hist[23] = (uint16_t)c23;
    int64_t m23 = (c23 << 6) + 40;
    int64_t c24 = hA[96]+hB[96]+hA[97]+hB[97]+hA[98]+hB[98]+hA[99]+hB[99];
    g_hist[24] = (uint16_t)c24;
    int64_t m24 = (c24 << 6) + 39;
    int64_t c25 = hA[100]+hB[100]+hA[101]+hB[101]+hA[102]+hB[102]+hA[103]+hB[103];
    g_hist[25] = (uint16_t)c25;
    int64_t m25 = (c25 << 6) + 38;
    int64_t c26 = hA[104]+hB[104]+hA[105]+hB[105]+hA[106]+hB[106]+hA[107]+hB[107];
    g_hist[26] = (uint16_t)c26;
    int64_t m26 = (c26 << 6) + 37;
    int64_t c27 = hA[108]+hB[108]+hA[109]+hB[109]+hA[110]+hB[110]+hA[111]+hB[111];
    g_hist[27] = (uint16_t)c27;
    int64_t m27 = (c27 << 6) + 36;
    int64_t c28 = hA[112]+hB[112]+hA[113]+hB[113]+hA[114]+hB[114]+hA[115]+hB[115];
    g_hist[28] = (uint16_t)c28;
    int64_t m28 = (c28 << 6) + 35;
    int64_t c29 = hA[116]+hB[116]+hA[117]+hB[117]+hA[118]+hB[118]+hA[119]+hB[119];
    g_hist[29] = (uint16_t)c29;
    int64_t m29 = (c29 << 6) + 34;
    int64_t c30 = hA[120]+hB[120]+hA[121]+hB[121]+hA[122]+hB[122]+hA[123]+hB[123];
    g_hist[30] = (uint16_t)c30;
    int64_t m30 = (c30 << 6) + 33;
    int64_t c31 = hA[124]+hB[124]+hA[125]+hB[125]+hA[126]+hB[126]+hA[127]+hB[127];
    g_hist[31] = (uint16_t)c31;
    int64_t m31 = (c31 << 6) + 32;
    int64_t c32 = hA[128]+hB[128]+hA[129]+hB[129]+hA[130]+hB[130]+hA[131]+hB[131];
    g_hist[32] = (uint16_t)c32;
    int64_t m32 = (c32 << 6) + 31;
    int64_t c33 = hA[132]+hB[132]+hA[133]+hB[133]+hA[134]+hB[134]+hA[135]+hB[135];
    g_hist[33] = (uint16_t)c33;
    int64_t m33 = (c33 << 6) + 30;
    int64_t c34 = hA[136]+hB[136]+hA[137]+hB[137]+hA[138]+hB[138]+hA[139]+hB[139];
    g_hist[34] = (uint16_t)c34;
    int64_t m34 = (c34 << 6) + 29;
    int64_t c35 = hA[140]+hB[140]+hA[141]+hB[141]+hA[142]+hB[142]+hA[143]+hB[143];
    g_hist[35] = (uint16_t)c35;
    int64_t m35 = (c35 << 6) + 28;
    int64_t c36 = hA[144]+hB[144]+hA[145]+hB[145]+hA[146]+hB[146]+hA[147]+hB[147];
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
