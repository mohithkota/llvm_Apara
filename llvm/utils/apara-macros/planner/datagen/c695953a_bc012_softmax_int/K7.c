/* Integer softmax approximation per row: exp(-d/16) ~ linear-interpolated power of two, output uint8 probabilities. */
#include <apara_c.h>
#include <stdint.h>
#define RMAX 6
#define CMAX 12
int g_rows, g_cols;
int16_t g_x[RMAX * CMAX];
int32_t g_e[RMAX * CMAX];
uint8_t g_out[RMAX * CMAX];
int32_t g_eref[RMAX * CMAX];
uint8_t g_ref[RMAX * CMAX];
int32_t g_checksum;

int main(void) {
  /* helpers init/compute/reference inlined by hand */
  { /*init*/
  g_rows = 5; g_cols = 11;
  for (int i = 0; i < g_rows * g_cols; i++) g_x[i] = (int16_t)(((i * 37 + 11) % 23 - 11) * 300);
}
  /* KERNEL BEGIN */
  { /*compute*/
  for (int r = 0; r < g_rows; r++) {
    int32_t mx = g_x[r * g_cols];
    for (int c = 1; c < g_cols; c++) if (g_x[r * g_cols + c] > mx) mx = g_x[r * g_cols + c];
    int32_t sum = 0;
    for (int c = 0; c < g_cols; c++) {
      int32_t nd = mx - g_x[r * g_cols + c];
      uint32_t un = (uint32_t)nd; int32_t q = (int32_t)(un >> 4), rr = (int32_t)(un & 15u);
      int32_t e = ((32 - rr) * 2048) >> (q < 31 ? q : 31);
      g_e[r * g_cols + c] = e;
      sum += e;
    }
    { uint64_t msum = (1ULL << 48) / (uint64_t)sum + 1;
      for (int c = 0; c < g_cols; c++) g_out[r * g_cols + c] = (uint8_t)(((uint64_t)(g_e[r * g_cols + c] * 255) * msum) >> 48); }
  }
}
  { /*reference*/
  int r = 0;
  while (r < g_rows) {
    int c = 0;
    int32_t mx = -32768;
    while (c < g_cols) { if (g_x[r * g_cols + c] > mx) mx = g_x[r * g_cols + c]; c++; }
    int32_t sum = 0;
    c = 0;
    while (c < g_cols) {
      int32_t nd = mx - g_x[r * g_cols + c];
      uint32_t un = (uint32_t)nd; int32_t v = (32 - (int32_t)(un & 15u)) * 2048;
      int32_t q = (int32_t)(un >> 4);
      v >>= (q < 31 ? q : 31);
      g_eref[r * g_cols + c] = v;
      sum += v;
      c++;
    }
    { uint64_t msum = (1ULL << 48) / (uint64_t)sum + 1;
      for (c = g_cols - 1; c >= 0; c--) g_ref[r * g_cols + c] = (uint8_t)(((uint64_t)(g_eref[r * g_cols + c] * 255) * msum) >> 48); }
    r++;
  }
}
  uint32_t s = 0;
  {
    int nt = g_rows * g_cols; int i = 0; uint32_t badacc = 0;
    for (; i + 3 < nt; i += 4) {
      badacc |= (uint32_t)(g_out[i] ^ g_ref[i]) | (uint32_t)(g_e[i] ^ g_eref[i]) | (uint32_t)(g_out[i + 1] ^ g_ref[i + 1]) | (uint32_t)(g_e[i + 1] ^ g_eref[i + 1])
              | (uint32_t)(g_out[i + 2] ^ g_ref[i + 2]) | (uint32_t)(g_e[i + 2] ^ g_eref[i + 2]) | (uint32_t)(g_out[i + 3] ^ g_ref[i + 3]) | (uint32_t)(g_e[i + 3] ^ g_eref[i + 3]);
      s = s * 923521u + ((uint32_t)g_out[i] * 29791u + (uint32_t)g_out[i + 1] * 961u + (uint32_t)g_out[i + 2] * 31u + (uint32_t)g_out[i + 3]);
    }
    for (; i < nt; i++) { badacc |= (uint32_t)(g_out[i] ^ g_ref[i]) | (uint32_t)(g_e[i] ^ g_eref[i]); s = s * 31u + g_out[i]; }
    if (badacc) return 13;
  }
  g_checksum = (int32_t)s;
  /* KERNEL END */
  return 0;
}
