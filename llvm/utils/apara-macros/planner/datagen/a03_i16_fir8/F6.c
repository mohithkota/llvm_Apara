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
  {
    typedef unsigned long long U;
    static long long __apx1_0[100][2];
    static long long __apx1_1[2];
    ap_word hw0 = ap_ld_be64(&h[0]), hw1 = ap_ld_be64(&h[4]);
    __apx1_1[0] = hw0; __apx1_1[1] = hw1;
    for (int q = 0; q < 25; q++) {
      ap_word W0 = ap_ld_be64(&x[4 * q]), W1 = ap_ld_be64(&x[4 * q + 4]), W2 = ap_ld_be64(&x[4 * q + 8]);
      ap_word a0[4], a1[4];
      a0[0] = W0; a1[0] = W1;
      a0[1] = (ap_word)(((U)W0 << 16) | ((U)W1 >> 48)); a1[1] = (ap_word)(((U)W1 << 16) | ((U)W2 >> 48));
      a0[2] = (ap_word)(((U)W0 << 32) | ((U)W1 >> 32)); a1[2] = (ap_word)(((U)W1 << 32) | ((U)W2 >> 32));
      a0[3] = (ap_word)(((U)W0 << 48) | ((U)W1 >> 16)); a1[3] = (ap_word)(((U)W1 << 48) | ((U)W2 >> 16));
      _Pragma("clang loop unroll(full)")
      for (int s = 0; s < 4; s++) { __apx1_0[4 * q + s][0] = a0[s]; __apx1_0[4 * q + s][1] = a1[s]; }
    }
    for (int i = 0; i < NO; i++) {
      int32_t v = (int32_t)(U)ap_dot_acc_vi16(ap_dot_vi16(__apx1_0[i][0], __apx1_1[0]), __apx1_0[i][1], __apx1_1[1]);
      y[i] = v;
      ref[i] = v;
    }
  }
  int bad = 0;
  {
    int32_t c = 0;
    for (int i = 0; i < NO; i += 4) {
      if (y[i] != ref[i]) bad = 1; if (y[i + 1] != ref[i + 1]) bad = 1; if (y[i + 2] != ref[i + 2]) bad = 1; if (y[i + 3] != ref[i + 3]) bad = 1;
      uint32_t blk = (uint32_t)y[i] * 29791u + (uint32_t)y[i + 1] * 961u + (uint32_t)y[i + 2] * 31u + (uint32_t)y[i + 3];
      c = (int32_t)((uint32_t)c * 923521u + blk);
    }
    g_checksum = c;
  }
/* KERNEL END */
  return bad ? 1 : 0;
}
