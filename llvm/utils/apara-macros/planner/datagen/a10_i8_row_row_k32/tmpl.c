// a10 template. switches: LD (pack arrays filled by word loads), REG (P row words in registers over j), TREE (4 independent dots then add),
// UNR (full unroll j and w), CHKD (reference loop by word-load dots), CHKJ (reference loop i-outer, row words reused over j)
#include <apara_c.h>
#include <stdint.h>
#define NI 6
#define NJ 5
#define K 32
int8_t g_P[NI * K];
int8_t g_Q[NJ * K];
int32_t g_S[NI * NJ];
int32_t g_ref[NI * NJ];
int32_t g_checksum;
#ifdef UNR
#define UJ _Pragma("clang loop unroll(full)")
#elif defined(DISJ)
#define UJ _Pragma("clang loop unroll(disable)")
#else
#define UJ
#endif
int main(void) {
  /* KERNEL BEGIN */
#ifdef INITI
    /* incremental modulo: r' = ((i*43+21) % 255) - 127 ; r' += 43, wrap by -255 via $cmov (no division) */
    { int32_t r = 21 - 127;
      _Pragma("clang loop unroll_count(8)")
      for (int i = 0; i < NI * K; i++) { g_P[i] = (int8_t)r; int32_t s = r - 85; r = (int32_t)ap_cmov_ge_i32(s, s - 127, r + 43); } }
    { int32_t r = 2 - 127;
      _Pragma("clang loop unroll_count(8)")
      for (int i = 0; i < NJ * K; i++) { g_Q[i] = (int8_t)r; int32_t s = r - 57; r = (int32_t)ap_cmov_ge_i32(s, s - 127, r + 71); } }
#else
    for (int i = 0; i < NI * K; i++) g_P[i] = (int8_t)((i * 43 + 21) % 255 - 127);
    for (int i = 0; i < NJ * K; i++) g_Q[i] = (int8_t)((i * 71 + 2) % 255 - 127);
#endif
    static long long __ap1_0[6][4];
    static long long __ap1_1[5][4];
#ifdef LD
    for (int u = 0; u < 6; u++) for (int w = 0; w < 4; w++) __ap1_0[u][w] = ap_ld_be64(&g_P[u * K + w * 8]);
    for (int u = 0; u < 5; u++) for (int w = 0; w < 4; w++) __ap1_1[u][w] = ap_ld_be64(&g_Q[u * K + w * 8]);
#else
    for (int __ap1u = 0; __ap1u < (6); __ap1u++) for (int __ap1w = 0; __ap1w < 4; __ap1w++) { unsigned long long __ap1x = 0; for (int __ap1b = 0; __ap1b < 8; __ap1b++) { int __ap1k = __ap1w * 8 + __ap1b + 0; __ap1x = (__ap1x << 8) | (__ap1k < 32 ? (uint8_t)g_P[__ap1u * K + __ap1k] : 0); } __ap1_0[__ap1u][__ap1w] = (long long)__ap1x; }
    for (int __ap1u = 0; __ap1u < (5); __ap1u++) for (int __ap1w = 0; __ap1w < 4; __ap1w++) { unsigned long long __ap1x = 0; for (int __ap1b = 0; __ap1b < 8; __ap1b++) { int __ap1k = __ap1w * 8 + __ap1b + 0; __ap1x = (__ap1x << 8) | (__ap1k < 32 ? (uint8_t)g_Q[__ap1u * K + __ap1k] : 0); } __ap1_1[__ap1u][__ap1w] = (long long)__ap1x; }
#endif
    for (int i = 0; i < NI; i++) {
#ifdef REG
        ap_word p0 = __ap1_0[i][0], p1 = __ap1_0[i][1], p2 = __ap1_0[i][2], p3 = __ap1_0[i][3];
#endif
        UJ
        for (int j = 0; j < NJ; j++) {
            int32_t acc = 0;
#ifdef REG
            ap_word q0 = __ap1_1[j][0], q1 = __ap1_1[j][1], q2 = __ap1_1[j][2], q3 = __ap1_1[j][3];
#ifdef TREE
            acc = (int32_t)((ap_dot_vi8(p0, q0) + ap_dot_vi8(p1, q1)) + (ap_dot_vi8(p2, q2) + ap_dot_vi8(p3, q3)));
#else
            acc = (int32_t)ap_dot_acc_vi8(ap_dot_acc_vi8(ap_dot_acc_vi8(ap_dot_vi8(p0, q0), p1, q1), p2, q2), p3, q3);
#endif
#else
            { long long __ap1d = 0; UJ for (int __ap1w = 0; __ap1w < 4; __ap1w++) __ap1d = ap_dot_acc_vi8(__ap1d, __ap1_0[i][__ap1w], __ap1_1[j][__ap1w]); acc = (int)((unsigned long long)acc + (unsigned long long)__ap1d); }
#endif
            g_S[i * NJ + j] = acc;
        }
    }
    int bad = 0;
    uint32_t cs = 0;
#if defined(CHKD) || defined(CHKJ)
    for (int j = 0; j < NJ; j++) {
        ap_word q0 = ap_ld_be64(&g_Q[j * K]), q1 = ap_ld_be64(&g_Q[j * K + 8]), q2 = ap_ld_be64(&g_Q[j * K + 16]), q3 = ap_ld_be64(&g_Q[j * K + 24]);
        for (int i = 0; i < NI; i++) {
            ap_word p0 = ap_ld_be64(&g_P[i * K]), p1 = ap_ld_be64(&g_P[i * K + 8]), p2 = ap_ld_be64(&g_P[i * K + 16]), p3 = ap_ld_be64(&g_P[i * K + 24]);
            int32_t s = (int32_t)((ap_dot_vi8(p0, q0) + ap_dot_vi8(p1, q1)) + (ap_dot_vi8(p2, q2) + ap_dot_vi8(p3, q3)));
            g_ref[i * NJ + j] = s;
            bad += (s != g_S[i * NJ + j]);
        }
    }
#else
    for (int j = 0; j < NJ; j++)
        for (int i = 0; i < NI; i++) {
            int32_t s = 0;
            int k = 0;
            while (k < K) { s += (int32_t)g_P[i * K + k] * (int32_t)g_Q[j * K + k]; k++; }
            g_ref[i * NJ + j] = s;
            bad += (s != g_S[i * NJ + j]);
        }
#endif
    for (int i = 0; i < NI * NJ; i++) cs = cs * 23u + (uint32_t)g_S[i];
    g_checksum = (int32_t)cs;
  /* KERNEL END */
    return bad ? 10 : 0;
}
