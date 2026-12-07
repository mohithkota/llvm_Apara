/* Multiply two 32-limb (base 256) big integers, schoolbook row by row with a carry, into 64 limbs.
   Reference sums each output column first and then propagates carries. */
#include <stdint.h>
#define L 32
uint8_t g_a[L];
uint8_t g_b[L];
uint8_t g_p[2 * L];
uint8_t g_q[2 * L];
int32_t g_checksum;

int main(void)
{
/* KERNEL BEGIN */
    for (int32_t i = 0; i < L; i++) {
        uint32_t carry = 0;
        uint32_t ai = g_a[i];
        for (int32_t j = 0; j < L; j++) {
            uint32_t t = g_p[i + j] + ai * g_b[j] + carry;
            g_p[i + j] = (uint8_t)(t & 255u);
            carry = t >> 8;
        }
        g_p[i + L] = (uint8_t)carry;
    }
/* KERNEL END */
    {
        uint32_t cs = 0;
        for (int32_t k = 0; k < 2 * L; k++) cs = cs * 31u + g_p[k];
        g_checksum = (int32_t)(cs & 0x7fffffffu);
    }
    {
        uint32_t carry = 0;
        for (int32_t k = 0; k < 2 * L; k++) {
            uint32_t acc = carry;
            int32_t lo = k - (L - 1) > 0 ? k - (L - 1) : 0;
            int32_t hi = k < L - 1 ? k : L - 1;
            for (int32_t i = lo; i <= hi; i++) acc += (uint32_t)g_a[i] * g_b[k - i];
            g_q[k] = (uint8_t)(acc & 255u);
            carry = acc >> 8;
        }
        for (int32_t k = 0; k < 2 * L; k++)
            if (g_q[k] != g_p[k]) return 2;
    }
    return 0;
}
