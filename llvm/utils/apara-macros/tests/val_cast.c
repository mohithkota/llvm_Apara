/* val_cast.c -- VALUE test: scalar $cast for every (source, destination) pair. Float sources use in-range values
 * (a float -> int64 overflow is undefined in C, so the reference could not state it). */
#include "val_common.h"
#define SRC_i8 A
#define SRC_i16 A
#define SRC_i32 A
#define SRC_i64 A
#define SRC_u8 A
#define SRC_u16 A
#define SRC_u32 A
#define SRC_u64 A
#define SRC_i4 A
#define SRC_u4 A
#define SRC_f4 F4
#define SRC_f8 F8
#define SRC_f16 F16
#define SRC_f32 G32
#define SRC_f64 F64
#define DECL(s, d) ap_word r_cast_##d##_from_##s[N];
#define RUN(s, d) for (int i = 0; i < N; i++) r_cast_##d##_from_##s[i] = ap_cast_##d##_from_##s(SRC_##s[i]);
T_CAST(DECL)
int main(void) { val_inputs(); T_CAST(RUN) return 0; }
