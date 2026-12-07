/* val_vcast.c -- VALUE test: vector $cast, same lane width / widening (-> pair) / narrowing (pair -> 1), every family. */
#include "val_common.h"
ap_word VF4[N], VF8[N], VF16[N], VF32[N];
static ap_word lanes(const ap_word *src, int n, int i) {
  unsigned long long w = 0;
  for (int k = 0; k < 64 / n; k++) w = (w << n) | ((unsigned long long)src[(i + k) % N] & ((1ULL << n) - 1));
  return (ap_word)w;
}
#define S_vi4 A
#define S_vi8 A
#define S_vi16 A
#define S_vi32 A
#define S_vu4 A
#define S_vu8 A
#define S_vu16 A
#define S_vu32 A
#define S_vf4 VF4
#define S_vf8 VF8
#define S_vf16 VF16
#define S_vf32 VF32
#define DS(d, s) ap_word r_vcast_##d##_from_##s[N];
#define DW(d, s) ap_word r_vcast_##d##_from_##s[2 * N];
#define RS(d, s) for (int i = 0; i < N; i++) r_vcast_##d##_from_##s[i] = ap_vcast_##d##_from_##s(S_##s[i]);
#define RW(d, s) for (int i = 0; i < N; i++) { ap_u128 p = ap_vcast_##d##_from_##s(S_##s[i]); \
                   r_vcast_##d##_from_##s[2 * i] = p[0]; r_vcast_##d##_from_##s[2 * i + 1] = p[1]; }
#define RN(d, s) for (int i = 0; i < N; i++) r_vcast_##d##_from_##s[i] = ap_vcast_##d##_from_##s(S_##s[i], S_##s[(i + 3) % N]);
T_VFAM(T_VS, DS) T_VFAM(T_VWD, DW) T_VFAM(T_VNR, DS)
int main(void) {
  val_inputs();
  for (int i = 0; i < N; i++) { VF4[i] = lanes(F4, 4, i); VF8[i] = lanes(F8, 8, i); VF16[i] = lanes(F16, 16, i); VF32[i] = lanes(G32, 32, i); }
  T_VFAM(T_VS, RS) T_VFAM(T_VWD, RW) T_VFAM(T_VNR, RN)
  return 0;
}
