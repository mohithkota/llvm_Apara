// Family: i16 data, 8-tap FIR with i32 accumulation, 100 outputs; reference is a scatter form (add each input into the outputs it feeds).
#include <apara_c.h>
#include <stdint.h>
#define MIX(c, v) c = (int32_t)((uint32_t)(c) * 31u + (uint32_t)(v))
#define NT 8
#define NO 100
int16_t x[NO + NT - 1];
int16_t h[NT];
int32_t y[NO], ref[NO];
int32_t g_checksum;
int main(void) {
/* KERNEL BEGIN */
  for (int i = 0; i < NO + NT - 1; i++) x[i] = (int16_t)((i * 977 + 13) % 4001 - 2000);
  for (int k = 0; k < NT; k++) h[k] = (int16_t)((k * 331 + 5) % 601 - 300);
  /* apara-macros R1x PACK: dot of 8 - 0 elements, 4 x 16-bit lanes; packed word copies (read-only arrays), zero-padded; original loop if they do not fit */
    static long long __apx1_0[100][2];
    static long long __apx1_1[2];
    int __apx1ok = 1; int __apx1nw = __apx1ok && (8) > 0 ? ((8) - 0 + 3) / 4 : 0;
    if (__apx1ok) { for (int __apx1u = 0; __apx1u < (100); __apx1u++) for (int __apx1w = 0; __apx1w < __apx1nw; __apx1w++) { unsigned long long __apx1x = 0; for (int __apx1b = 0; __apx1b < 4; __apx1b++) { int __apx1k = __apx1w * 4 + __apx1b + 0; __apx1x = (__apx1x << 16) | (__apx1k < 8 ? (uint16_t)x[__apx1u + __apx1k] : 0); } __apx1_0[__apx1u][__apx1w] = (long long)__apx1x; } for (int __apx1w = 0; __apx1w < __apx1nw; __apx1w++) { unsigned long long __apx1x = 0; for (int __apx1b = 0; __apx1b < 4; __apx1b++) { int __apx1k = __apx1w * 4 + __apx1b + 0; __apx1x = (__apx1x << 16) | (__apx1k < 8 ? (uint16_t)h[__apx1k] : 0); } __apx1_1[__apx1w] = (long long)__apx1x; } }
    for (int i = 0; i < NO; i++) {
    int32_t s = 0;
    { long long __apx1d = 0; for (int __apx1w = 0; __apx1w < __apx1nw; __apx1w++) __apx1d = __dot_acc_vi16(__apx1d, __apx1_0[i][__apx1w], __apx1_1[__apx1w]); s = (int)((unsigned long long)s + (unsigned long long)__apx1d); };
    y[i] = s;
  }
  {
    int32_t h0 = h[0], h1 = h[1], h2 = h[2], h3 = h[3], h4 = h[4], h5 = h[5], h6 = h[6], h7 = h[7];
    for (int o = 0; o < NO; o++)
      ref[o] = h0 * x[o] + h1 * x[o + 1] + h2 * x[o + 2] + h3 * x[o + 3] + h4 * x[o + 4] + h5 * x[o + 5] + h6 * x[o + 6] + h7 * x[o + 7];
  }
  int bad = 0;
  for (int i = 0; i < NO; i++) { if (y[i] != ref[i]) bad = 1; MIX(g_checksum, y[i]); }
/* KERNEL END */
  return bad ? 1 : 0;
}
