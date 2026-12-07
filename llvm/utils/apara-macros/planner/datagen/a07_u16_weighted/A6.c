// Tests: uint16 x uint16 weighted sums (values up to 30000, uint64 accumulator), K = 6, rows x weight sets.
// Expected: R1 PACK rewrites the dot loop (unsigned 16-bit lanes); R2 unroll on the weight-set loop.
#include <stdint.h>
#define NR 11
#define NW 5
#define K 6
uint16_t g_D[NR * K];
uint16_t g_Wt[NW * K];
uint64_t g_ws[NR * NW];
uint64_t g_ref[NR * NW];
int32_t g_checksum;
int main(void) {
/* KERNEL BEGIN */
    for (int i = 0; i < NR * K; i++) g_D[i] = (uint16_t)((i * 4093 + 101) % 30001);
    for (int i = 0; i < NW * K; i++) g_Wt[i] = (uint16_t)((i * 7919 + 37) % 30001);
    /* apara-macros R1x PACK: dot of 6 - 0 elements, 4 x 16-bit lanes; packed word copies (read-only arrays), zero-padded; original loop if they do not fit */
    static long long __apx1_0[11][2];
    static long long __apx1_1[5][2];
    int __apx1ok = 1; int __apx1nw = __apx1ok && (6) > 0 ? ((6) - 0 + 3) / 4 : 0;
    if (__apx1ok) { for (int __apx1u = 0; __apx1u < (11); __apx1u++) for (int __apx1w = 0; __apx1w < __apx1nw; __apx1w++) { unsigned long long __apx1x = 0; for (int __apx1b = 0; __apx1b < 4; __apx1b++) { int __apx1k = __apx1w * 4 + __apx1b + 0; __apx1x = (__apx1x << 16) | (__apx1k < 6 ? (uint16_t)g_D[__apx1u * K + __apx1k] : 0); } __apx1_0[__apx1u][__apx1w] = (long long)__apx1x; } for (int __apx1u = 0; __apx1u < (5); __apx1u++) for (int __apx1w = 0; __apx1w < __apx1nw; __apx1w++) { unsigned long long __apx1x = 0; for (int __apx1b = 0; __apx1b < 4; __apx1b++) { int __apx1k = __apx1w * 4 + __apx1b + 0; __apx1x = (__apx1x << 16) | (__apx1k < 6 ? (uint16_t)g_Wt[__apx1u * K + __apx1k] : 0); } __apx1_1[__apx1u][__apx1w] = (long long)__apx1x; } }
    for (int r = 0; r < NR; r++) {
        
_Pragma("clang loop unroll(full)")
for (int w = 0; w < NW; w++) {
            uint64_t acc = 0;
            { long long __apx1d = 0; for (int __apx1w = 0; __apx1w < __apx1nw; __apx1w++) __apx1d = __dot_acc_vu16(__apx1d, __apx1_0[r][__apx1w], __apx1_1[w][__apx1w]); acc = (unsigned long long)((unsigned long long)acc + (unsigned long long)__apx1d); };
            g_ws[r * NW + w] = acc;
        }
    }
    int bad = 0;
    uint32_t cs = 0;
    for (int r = 0; r < NR; r++) {
        long long q0 = __apx1_0[r][0], q1 = __apx1_0[r][1];
        uint32_t rc = 0; int nb = 0;
        _Pragma("clang loop unroll(full)")
        for (int w = 0; w < NW; w++) {
            int idx = r * NW + w;
            uint64_t s = (unsigned long long)__dot_acc_vu16(__dot_acc_vu16(0, q0, __apx1_1[w][0]), q1, __apx1_1[w][1]);
            g_ref[idx] = s;
            bad += (s != g_ws[idx]);
            uint32_t x = (uint32_t)(g_ws[idx] ^ (g_ws[idx] >> 32));
            rc += x * (w == 0 ? 28561u : w == 1 ? 2197u : w == 2 ? 169u : w == 3 ? 13u : 1u);
        }
        cs = cs * 371293u + rc;
    }
    g_checksum = (int32_t)cs;
/* KERNEL END */
    return bad ? 7 : 0;
}
