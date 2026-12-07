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
    for (int32_t b = 0; b < NB; b++)
        g_hist[b] = 0;
    int64_t M35 = 35 * ((((int64_t)1 << 22) + width - 1) / width);
    int64_t K = ((int64_t)1 << 22) - (int64_t)lo * M35;
    uint8_t h0[40];
    uint8_t h1[40];
    uint8_t h2[40];
    uint8_t h3[40];
    uint8_t h4[40];
    uint8_t h5[40];
    uint8_t h6[40];
    uint8_t h7[40];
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
    _Pragma("clang loop unroll_count(2)")
    for (int32_t i = 0; i < NPIX; i += 8) {
        ap_word w = ap_ld_be64(&g_px[i]);
        { int64_t q = ((int64_t)ap_slice(w, 63, 56) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          h0[q]++; }
        { int64_t q = ((int64_t)ap_slice(w, 55, 48) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          h1[q]++; }
        { int64_t q = ((int64_t)ap_slice(w, 47, 40) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          h2[q]++; }
        { int64_t q = ((int64_t)ap_slice(w, 39, 32) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          h3[q]++; }
        { int64_t q = ((int64_t)ap_slice(w, 31, 24) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          h4[q]++; }
        { int64_t q = ((int64_t)ap_slice(w, 23, 16) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          h5[q]++; }
        { int64_t q = ((int64_t)ap_slice(w, 15, 8) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          h6[q]++; }
        { int64_t q = ((int64_t)ap_slice(w, 7, 0) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          h7[q]++; }
    }
    for (int32_t b = 0; b < NB; b++)
        g_hist[b] = (uint16_t)(h0[b]+h1[b]+h2[b]+h3[b]+h4[b]+h5[b]+h6[b]+h7[b]);
    int32_t best = 0;
    for (int32_t b = 1; b < NB; b++)
        if (g_hist[b] > g_hist[best])
            best = b;
    g_maxbin = best;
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
