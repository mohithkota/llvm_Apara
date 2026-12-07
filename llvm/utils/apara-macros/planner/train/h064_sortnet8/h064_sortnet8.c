/* Sort groups of 8 uint16 values with the 19-comparator odd-even merge sorting network. */
#include <stdint.h>
#define MAXG 40
uint16_t g_x[MAXG * 8];
int32_t g_groups;
uint16_t g_out[MAXG * 8];
uint16_t g_ref[MAXG * 8];
int32_t g_checksum;

#define CS(a, b) do { if (v[a] > v[b]) { uint16_t t_ = v[a]; v[a] = v[b]; v[b] = t_; } } while (0)

int main(void) {
  int groups = g_groups;
  if (groups < 1) groups = 1;
  if (groups > MAXG) groups = MAXG;
  /* KERNEL BEGIN */
  for (int g = 0; g < groups; g++) {
    uint16_t v[8];
    for (int i = 0; i < 8; i++) v[i] = g_x[g * 8 + i];
    CS(0, 2); CS(1, 3); CS(4, 6); CS(5, 7);
    CS(0, 4); CS(1, 5); CS(2, 6); CS(3, 7);
    CS(0, 1); CS(2, 3); CS(4, 5); CS(6, 7);
    CS(2, 4); CS(3, 5);
    CS(1, 4); CS(3, 6);
    CS(1, 2); CS(3, 4); CS(5, 6);
    for (int i = 0; i < 8; i++) g_out[g * 8 + i] = v[i];
  }
  /* KERNEL END */
  for (int i = 0; i < groups * 8; i++) {
    int base = (i / 8) * 8;
    uint16_t val = g_x[i];
    int j = i - 1;
    while (j >= base && g_ref[j] > val) { g_ref[j + 1] = g_ref[j]; j--; }
    g_ref[j + 1] = val;
  }
  uint32_t cs = 0;
  for (int k = 0; k < groups * 8; k++) {
    if (g_out[k] != g_ref[k]) return 19;
    cs = cs * 31u + g_out[k];
  }
  g_checksum = (int32_t)cs;
  return 0;
}
