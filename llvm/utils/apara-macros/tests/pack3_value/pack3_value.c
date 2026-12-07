#include <apara_c.h>
/* value test 2026-12-06: ap_pack_64_8, ap_pack_128_64, ap_pack_256_64, ap_ld_be32 against the gcc reference */
static const unsigned long long T[16] = {0x8000000000000081ULL, 0x0123456789abcdefULL, 0xffffffffffffffffULL, 0x0ULL,
  0x7fULL, 0x80ULL, 0xdeadbeefcafebabeULL, 0x00ff00ff00ff00ffULL, 0x1122334455667788ULL, 0x99aabbccddeeff00ULL,
  0x5555aaaa5555aaaaULL, 0x1ULL, 0xfeULL, 0x8000000000000000ULL, 0x7fffffffffffffffULL, 0x0102030405060708ULL};
unsigned long long In[16];
unsigned char Bytes[64];
ap_word R8[16], R128[32], R256[64], Rbe[16];
int main(void) {
  for (int i = 0; i < 16; i++) In[i] = T[i];
  for (int i = 0; i < 64; i++) Bytes[i] = (unsigned char)(T[i & 15] >> (8 * (i & 7)));
  for (int k = 0; k < 16; k++) {
    ap_u256 a = {(ap_word)In[k], (ap_word)In[(k + 1) & 15], (ap_word)In[(k + 2) & 15], (ap_word)In[(k + 3) & 15]};
    ap_u256 b = {(ap_word)In[(k + 5) & 15], (ap_word)In[(k + 7) & 15], (ap_word)In[(k + 11) & 15], (ap_word)In[(k + 13) & 15]};
    R8[k] = ap_pack_64_8(a, b);
    ap_u128 q = {(ap_word)In[k], (ap_word)In[(k + 9) & 15]};
    ap_u128 p = ap_pack_128_64(q); R128[2 * k] = p[0]; R128[2 * k + 1] = p[1];
    ap_u256 w = ap_pack_256_64(b); for (int j = 0; j < 4; j++) R256[4 * k + j] = w[j];
    Rbe[k] = ap_ld_be32(&Bytes[4 * k]);
  }
  return 0;
}
