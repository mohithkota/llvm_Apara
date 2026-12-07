/* byte-order check (2026-12-06): how are uint16 / uint32 array elements laid out in APARA's big-endian 64-bit words?
   ap_ld_be64 / ap_ld_be32 on such arrays vs gcc's reference (bytes in memory order, most significant first). */
#include <apara_c.h>
#include <stdint.h>
uint16_t g_h[8]; uint32_t g_w[4]; uint8_t g_b[8];
uint64_t r_h64, r_w64, r_b64; uint32_t r_h32;
int main(void) {
  for (int i = 0; i < 8; i++) { g_h[i] = (uint16_t)(0x1100 + i * 0x0101); g_b[i] = (uint8_t)(0x10 + i); }
  for (int i = 0; i < 4; i++) g_w[i] = 0x01020304u * (uint32_t)(i + 1);
  r_b64 = (uint64_t)ap_ld_be64(&g_b[0]);
  r_h64 = (uint64_t)ap_ld_be64(&g_h[0]);
  r_h32 = (uint32_t)ap_ld_be32(&g_h[0]);
  r_w64 = (uint64_t)ap_ld_be64(&g_w[0]);
  return 0;
}
