/* val_common.h -- shared inputs for the APARA-C VALUE tests: our compiler (apara_c.h -> one instruction each) vs gcc
 * (compiler/include/apara_c.h = documented meaning). Every result array is an output global: the t1 oracle compares
 * all of them; a mismatch names the array = the macro. Inputs set at run time (no constant folding). */
#include <apara_c.h>
#include "ap_lists.h"
#define N 8
ap_word A[N], B[N], BD[N], BS[N];          /* raw 64-bit operands; BD: nonzero divisors; BS: shift counts 0..7 */
ap_word F4[N], F8[N], F16[N], F32[N], F64[N], G4[N], G8[N], G16[N], G32[N], G64[N];   /* float bit patterns */
static void val_inputs(void) {
  static const unsigned long long a[N] = {0x0ULL, 0x1ULL, 0xffffffffffffffffULL, 0x7fULL, 0x80ULL, 0x0123456789abcdefULL,
                                          0xfedcba9876543210ULL, 0x8000000000000001ULL};
  static const unsigned long long b[N] = {0x5ULL, 0xfffffffffffffff3ULL, 0x3ULL, 0x7fffULL, 0xff80ULL, 0x00000000ffff0001ULL,
                                          0x13579bdf2468ace0ULL, 0x2ULL};
  static const long long bd[N] = {3, -7, 5, 1, 2, -3, 11, 13};
  static const long long bs[N] = {0, 1, 2, 3, 5, 6, 7, 4};
  static const unsigned long long f4[N] = {0x2, 0x4, 0x3, 0xa, 0x5, 0x1, 0x6, 0x7};            /* 1, 2, 1.5, -1, 3, .5, 4, 6 */
  static const unsigned long long g4[N] = {0x2, 0x1, 0x4, 0x2, 0x9, 0x3, 0x1, 0xc};
  static const unsigned long long f8[N] = {0x38, 0x40, 0x3c, 0xb8, 0x44, 0x30, 0x01, 0x77};
  static const unsigned long long g8[N] = {0x30, 0x38, 0x40, 0x44, 0xb0, 0x3c, 0x01, 0x38};
  static const unsigned long long f16[N] = {0x3c00, 0x4000, 0x3e00, 0xbc00, 0x4200, 0x3800, 0x0001, 0x7bff};
  static const unsigned long long g16[N] = {0x3800, 0x3c00, 0x4000, 0x4200, 0xb800, 0x3e00, 0x0001, 0x3c00};
  static const unsigned long long f32[N] = {0x3f800000, 0x40000000, 0x3fc00000, 0xbf800000, 0x40400000, 0x3f000000, 0x3eaaaaab, 0x7f7fffff};
  static const unsigned long long g32[N] = {0x3f000000, 0x3f800000, 0x40000000, 0x40400000, 0xbf000000, 0x3fc00000, 0x40490fdb, 0x3f800000};
  static const unsigned long long f64[N] = {0x3ff0000000000000ULL, 0x4000000000000000ULL, 0x3ff8000000000000ULL, 0xbff0000000000000ULL,
                                            0x4008000000000000ULL, 0x3fe0000000000000ULL, 0x3fd5555555555555ULL, 0x400921fb54442d18ULL};
  static const unsigned long long g64[N] = {0x3fe0000000000000ULL, 0x3ff0000000000000ULL, 0x4000000000000000ULL, 0x4008000000000000ULL,
                                            0xbfe0000000000000ULL, 0x3ff8000000000000ULL, 0x4005bf0a8b145769ULL, 0x3ff0000000000000ULL};
  for (int i = 0; i < N; i++) {
    A[i] = (ap_word)a[i]; B[i] = (ap_word)b[i]; BD[i] = bd[i]; BS[i] = bs[i];
    F4[i] = (ap_word)f4[i]; F8[i] = (ap_word)f8[i]; F16[i] = (ap_word)f16[i]; F32[i] = (ap_word)f32[i]; F64[i] = (ap_word)f64[i];
    G4[i] = (ap_word)g4[i]; G8[i] = (ap_word)g8[i]; G16[i] = (ap_word)g16[i]; G32[i] = (ap_word)g32[i]; G64[i] = (ap_word)g64[i];
  }
}
