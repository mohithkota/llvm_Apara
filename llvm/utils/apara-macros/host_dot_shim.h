/* host_dot_shim.h: host (gcc) stand-in for the APARA $dot builtins, for testing rewritten C on the host only. */
#include <stdint.h>
static long long __dot_acc_vi8(long long d, long long a, long long b) { for (int i = 0; i < 8; i++) d += (long long)(int8_t)(a >> (8 * i)) * (int8_t)(b >> (8 * i)); return d; }
static long long __dot_acc_vu8(long long d, long long a, long long b) { for (int i = 0; i < 8; i++) d += (long long)(uint8_t)(a >> (8 * i)) * (uint8_t)(b >> (8 * i)); return d; }
static long long __dot_acc_vi16(long long d, long long a, long long b) { for (int i = 0; i < 4; i++) d += (long long)(int16_t)(a >> (16 * i)) * (int16_t)(b >> (16 * i)); return d; }
static long long __dot_acc_vu16(long long d, long long a, long long b) { for (int i = 0; i < 4; i++) d += (long long)(uint16_t)(a >> (16 * i)) * (uint16_t)(b >> (16 * i)); return d; }
