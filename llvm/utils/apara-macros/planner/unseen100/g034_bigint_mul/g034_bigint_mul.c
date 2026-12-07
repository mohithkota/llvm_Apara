/* Multi-word multiplication of uint32-limb numbers (24 limbs -> 48-limb products) by schoolbook
   rows with 64-bit carries, for four pairs. Checked by column-wise (Comba) multiplication over
   16-bit digits with a 64-bit column accumulator. */
#include <stdint.h>

#define L 24
#define NP 4

uint32_t g_a[NP][L];
uint32_t g_b[NP][L];
uint32_t g_p[NP][2 * L];
uint16_t g_da[2 * L];
uint16_t g_db[2 * L];
uint16_t g_dp[4 * L];
int32_t g_checksum;

static void init(void)
{
    uint32_t s = 2463534242u;
    for (int p = 0; p < NP; p++)
        for (int i = 0; i < L; i++) {
            s ^= s << 13;
            s ^= s >> 17;
            s ^= s << 5;
            g_a[p][i] = s;
            s ^= s << 13;
            s ^= s >> 17;
            s ^= s << 5;
            g_b[p][i] = s;
        }
    for (int i = 0; i < L; i++)
        g_a[1][i] = g_b[1][i] = 0xFFFFFFFFu; /* worst-case carries */
    for (int i = L / 2; i < L; i++)
        g_b[2][i] = 0; /* shorter operand */
}

static void mul(void)
{
    for (int p = 0; p < NP; p++) {
        uint32_t *r = g_p[p];
        for (int k = 0; k < 2 * L; k++)
            r[k] = 0;
        for (int i = 0; i < L; i++) {
            uint64_t carry = 0;
            uint64_t ai = g_a[p][i];
            for (int j = 0; j < L; j++) {
                uint64_t t = ai * g_b[p][j] + r[i + j] + carry;
                r[i + j] = (uint32_t)t;
                carry = t >> 32;
            }
            r[i + L] = (uint32_t)carry;
        }
    }
}

static int check(void)
{
    for (int p = 0; p < NP; p++) {
        for (int i = 0; i < L; i++) {
            g_da[2 * i] = (uint16_t)(g_a[p][i] & 0xFFFFu);
            g_da[2 * i + 1] = (uint16_t)(g_a[p][i] >> 16);
            g_db[2 * i] = (uint16_t)(g_b[p][i] & 0xFFFFu);
            g_db[2 * i + 1] = (uint16_t)(g_b[p][i] >> 16);
        }
        const int D = 2 * L;
        uint64_t acc = 0;
        for (int k = 0; k < 2 * D; k++) {
            int lo = k - (D - 1) > 0 ? k - (D - 1) : 0;
            int hi = k < D - 1 ? k : D - 1;
            for (int i = lo; i <= hi; i++)
                acc += (uint32_t)g_da[i] * (uint32_t)g_db[k - i];
            g_dp[k] = (uint16_t)(acc & 0xFFFFu);
            acc >>= 16;
        }
        if (acc != 0)
            return 50 + p;
        for (int k = 0; k < 2 * L; k++) {
            uint32_t limb = (uint32_t)g_dp[2 * k] | ((uint32_t)g_dp[2 * k + 1] << 16);
            if (limb != g_p[p][k])
                return 1 + p;
        }
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    mul();
    uint32_t cs = 0;
    for (int p = 0; p < NP; p++)
        for (int k = 0; k < 2 * L; k++)
            cs = cs * 33u + g_p[p][k];
    g_checksum = (int32_t)(cs >> 1);
        /* KERNEL END */
return check();
}
