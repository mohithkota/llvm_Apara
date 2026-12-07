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
    uint64_t M = ((1u << 22) + (uint32_t)width - 1) / (uint32_t)width;
    uint32_t span = (uint32_t)(hi - lo);
    for (int32_t i = 0; i < NPIX; i += 8) {
        ap_word w = ap_ld_be64(&g_px[i]);
        { uint32_t v = (uint32_t)ap_slice(w, 63, 56);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
        { uint32_t v = (uint32_t)ap_slice(w, 55, 48);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
        { uint32_t v = (uint32_t)ap_slice(w, 47, 40);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
        { uint32_t v = (uint32_t)ap_slice(w, 39, 32);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
        { uint32_t v = (uint32_t)ap_slice(w, 31, 24);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
        { uint32_t v = (uint32_t)ap_slice(w, 23, 16);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
        { uint32_t v = (uint32_t)ap_slice(w, 15, 8);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
        { uint32_t v = (uint32_t)ap_slice(w, 7, 0);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
    }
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
