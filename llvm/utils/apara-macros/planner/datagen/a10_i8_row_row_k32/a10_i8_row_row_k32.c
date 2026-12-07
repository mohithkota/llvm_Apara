// Tests: row-times-row int8 product S[i][j] = sum_k P[i*32+k] * Q[j*32+k], both strides 1, K = 32.
// Expected: R1 PACK rewrites the dot loop (aligned rows); R2 unroll on the j loop.
#include <stdint.h>
#define NI 6
#define NJ 5
#define K 32
int8_t g_P[NI * K];
int8_t g_Q[NJ * K];
int32_t g_S[NI * NJ];
int32_t g_ref[NI * NJ];
int32_t g_checksum;
int main(void) {
  /* KERNEL BEGIN */
    for (int i = 0; i < NI * K; i++) g_P[i] = (int8_t)((i * 43 + 21) % 255 - 127);
    for (int i = 0; i < NJ * K; i++) g_Q[i] = (int8_t)((i * 71 + 2) % 255 - 127);
    /* apara-macros R1 PACK: 32-element dot, 8 x 8-bit lanes; packed word copies (read-only arrays), zero-padded to 32 */
    static long long __ap1_0[6][4];
    for (int __ap1u = 0; __ap1u < (6); __ap1u++) for (int __ap1w = 0; __ap1w < 4; __ap1w++) { unsigned long long __ap1x = 0; for (int __ap1b = 0; __ap1b < 8; __ap1b++) { int __ap1k = __ap1w * 8 + __ap1b + 0; __ap1x = (__ap1x << 8) | (__ap1k < 32 ? (uint8_t)g_P[__ap1u * K + __ap1k] : 0); } __ap1_0[__ap1u][__ap1w] = (long long)__ap1x; }
    static long long __ap1_1[5][4];
    for (int __ap1u = 0; __ap1u < (5); __ap1u++) for (int __ap1w = 0; __ap1w < 4; __ap1w++) { unsigned long long __ap1x = 0; for (int __ap1b = 0; __ap1b < 8; __ap1b++) { int __ap1k = __ap1w * 8 + __ap1b + 0; __ap1x = (__ap1x << 8) | (__ap1k < 32 ? (uint8_t)g_Q[__ap1u * K + __ap1k] : 0); } __ap1_1[__ap1u][__ap1w] = (long long)__ap1x; }
    for (int i = 0; i < NI; i++) {
        for (int j = 0; j < NJ; j++) {
            int32_t acc = 0;
            { long long __ap1d = 0; for (int __ap1w = 0; __ap1w < 4; __ap1w++) __ap1d = __dot_acc_vi8(__ap1d, __ap1_0[i][__ap1w], __ap1_1[j][__ap1w]); acc = (int)((unsigned long long)acc + (unsigned long long)__ap1d); };
            g_S[i * NJ + j] = acc;
        }
    }
    int bad = 0;
    uint32_t cs = 0;
    for (int j = 0; j < NJ; j++)
        for (int i = 0; i < NI; i++) {
            int32_t s = 0;
            int k = 0;
            while (k < K) { s += (int32_t)g_P[i * K + k] * (int32_t)g_Q[j * K + k]; k++; }
            g_ref[i * NJ + j] = s;
            bad += (s != g_S[i * NJ + j]);
        }
    for (int i = 0; i < NI * NJ; i++) cs = cs * 23u + (uint32_t)g_S[i];
    g_checksum = (int32_t)cs;
    /* KERNEL END */
  return bad ? 10 : 0;
}
