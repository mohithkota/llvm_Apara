// Histogram equalisation of a uint8 image (runtime size): histogram, CDF, lookup table, remap; reference builds the CDF downward from the total.
#include <apara_c.h>
#include <stdint.h>
#define HM 32
#define WM 32
#define NEL(a) ((int)(sizeof(a) / sizeof((a)[0])))
int g_h, g_w;
uint8_t g_in[HM * WM];
uint8_t g_out[HM * WM], g_ref[HM * WM];
int32_t g_hist[256], g_cdf[256], g_hist2[256], g_cdf2[256];
uint8_t g_lut[256];
int32_t g_checksum;
int main(void) {
/* KERNEL BEGIN */
  g_h = 29; g_w = 31;
  for (int i = 0; i < NEL(g_in); i++) g_in[i] = (uint8_t)((((i * 37 + 11) % 256) * ((i % 5) + 1)) >> 3);
  int n = g_h * g_w;
  /*SUB*/
  {
    int32_t hh[4][256]; for (int v = 0; v < 256; v++) { hh[0][v] = 0; hh[1][v] = 0; hh[2][v] = 0; hh[3][v] = 0; }
    for (int y = 0; y < g_h; y++) {
      int x = 0;
      for (; x + 3 < g_w; x += 4) { hh[0][g_in[y * WM + x]]++; hh[1][g_in[y * WM + x + 1]]++; hh[2][g_in[y * WM + x + 2]]++; hh[3][g_in[y * WM + x + 3]]++; }
      for (; x < g_w; x++) hh[0][g_in[y * WM + x]]++;
    }
    for (int v = 0; v < 256; v++) { int32_t t = hh[0][v] + hh[1][v] + hh[2][v] + hh[3][v]; g_hist[v] = t; g_hist2[v] = t; }
  }
  int32_t run = 0, cmin = 0;
  for (int v = 0; v < 256; v++) {
    run += g_hist[v];
    g_cdf[v] = run;
    if (cmin == 0 && run > 0) cmin = run;
  }
  {
    int32_t d = n - cmin; uint64_t m = d > 0 ? ((1ULL << 40) / (uint64_t)d + 1) : 0;
    for (int v = 0; v < 256; v++) {
      int32_t c = g_cdf[v];
      g_lut[v] = (uint8_t)(n == cmin ? v : (c > cmin ? (int)((((uint64_t)((c - cmin) * 255)) * m) >> 40) : 0));
    }
  }
  for (int y = 0; y < g_h; y++)
    for (int x = 0; x < g_w; x++) g_out[y * WM + x] = g_lut[g_in[y * WM + x]];
  int p = n;
  p = 0;
  g_cdf2[255] = n;
  for (int v = 255; v > 0; v--) g_cdf2[v - 1] = g_cdf2[v] - g_hist2[v];
  int first = 0;
  while (g_cdf2[first] == 0) first++;
  int32_t cmin2 = g_cdf2[first];
  {
    int32_t d = n - cmin2; uint64_t m = d > 0 ? ((1ULL << 40) / (uint64_t)d + 1) : 0;
    uint8_t lut2[256];
    for (int v = 0; v < 256; v++) {
      int32_t c = g_cdf2[v];
      lut2[v] = (uint8_t)(n == cmin2 ? v : (c > cmin2 ? (int)((((uint64_t)((c - cmin2) * 255)) * m) >> 40) : 0));
    }
    for (int y = 0; y < g_h; y++)
      for (int x = 0; x < g_w; x++) g_ref[y * WM + x] = lut2[g_in[y * WM + x]];
  }
  int rc = 0;
  /*CMP*/
  for (int i = 0; i < NEL(g_out); i += 8) if (ap_ld_be64(&g_out[i]) != ap_ld_be64(&g_ref[i])) rc = 29;
  uint32_t cs = 0;
  for (int i = 0; i < NEL(g_out); i += 8) {
    ap_word w = ap_ld_be64(&g_out[i]);
    cs = cs * 2487512833u + ((uint32_t)ap_slice(w, 63, 56) * 1742810335u + (uint32_t)ap_slice(w, 55, 48) * 887503681u + (uint32_t)ap_slice(w, 47, 40) * 28629151u + (uint32_t)ap_slice(w, 39, 32) * 923521u + (uint32_t)ap_slice(w, 31, 24) * 29791u + (uint32_t)ap_slice(w, 23, 16) * 961u + (uint32_t)ap_slice(w, 15, 8) * 31u + (uint32_t)ap_slice(w, 7, 0) * 1u);
  }
  g_checksum = (int32_t)cs;
/* KERNEL END */
  return rc;
}
