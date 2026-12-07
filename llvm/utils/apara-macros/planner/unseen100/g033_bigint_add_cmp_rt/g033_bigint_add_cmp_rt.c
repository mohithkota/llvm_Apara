/* Multi-word arithmetic on uint32 limbs (little-endian, limb count from a global): sum with carry,
   difference with borrow and three-way compare for several pairs of numbers.
   Checked against 16-bit half-limb arithmetic and a low-to-high compare. */
#include <stdint.h>

#define MAXL 64
#define NUM 6

uint32_t g_num[NUM][MAXL];
uint32_t g_sum[NUM][MAXL + 1];
uint32_t g_dif[NUM][MAXL];
int8_t g_cmp[NUM];
uint32_t g_rsum[MAXL + 1];
uint32_t g_rdif[MAXL];
int g_l;
int32_t g_checksum;

static void init(void)
{
    uint32_t s = 0x12345678u;
    for (int p = 0; p < NUM; p++)
        for (int i = 0; i < g_l; i++) {
            s = s * 1664525u + 1013904223u;
            g_num[p][i] = s;
        }
    /* make some special cases: equal numbers, all-ones carry chains, equal high limbs */
    for (int i = 0; i < g_l; i++) {
        g_num[3][i] = g_num[2][i];
        g_num[4][i] = 0xFFFFFFFFu;
    }
    g_num[5][g_l - 1] = g_num[0][g_l - 1];
    g_num[5][g_l - 2] = g_num[0][g_l - 2];
}

static void compute(void)
{
    for (int p = 0; p < NUM; p++) {
        const uint32_t *a = g_num[p];
        const uint32_t *b = g_num[(p + 1) % NUM];
        uint64_t c = 0;
        for (int i = 0; i < g_l; i++) {
            c += (uint64_t)a[i] + b[i];
            g_sum[p][i] = (uint32_t)c;
            c >>= 32;
        }
        g_sum[p][g_l] = (uint32_t)c;
        uint32_t borrow = 0;
        for (int i = 0; i < g_l; i++) {
            uint32_t d = a[i] - b[i];
            uint32_t nb = (a[i] < b[i]) || (d < borrow);
            g_dif[p][i] = d - borrow;
            borrow = nb;
        }
        int r = 0;
        for (int i = g_l - 1; i >= 0; i--) {
            if (a[i] != b[i]) {
                r = a[i] > b[i] ? 1 : -1;
                break;
            }
        }
        g_cmp[p] = (int8_t)r;
    }
}

static int check(void)
{
    for (int p = 0; p < NUM; p++) {
        const uint32_t *a = g_num[p];
        const uint32_t *b = g_num[(p + 1) % NUM];
        uint32_t carry = 0, borrow = 0;
        int i = 0;
        while (i < g_l) {
            uint32_t lo = (a[i] & 0xFFFFu) + (b[i] & 0xFFFFu) + carry;
            uint32_t hi = (a[i] >> 16) + (b[i] >> 16) + (lo >> 16);
            carry = hi >> 16;
            g_rsum[i] = ((hi & 0xFFFFu) << 16) | (lo & 0xFFFFu);
            /* subtraction on halves with an explicit 0x10000 bias */
            uint32_t dl = 0x10000u + (a[i] & 0xFFFFu) - (b[i] & 0xFFFFu) - borrow;
            uint32_t bl = dl < 0x10000u;
            uint32_t dh = 0x10000u + (a[i] >> 16) - (b[i] >> 16) - bl;
            borrow = dh < 0x10000u;
            g_rdif[i] = ((dh & 0xFFFFu) << 16) | (dl & 0xFFFFu);
            i++;
        }
        g_rsum[g_l] = carry;
        for (i = 0; i <= g_l; i++)
            if (g_rsum[i] != g_sum[p][i])
                return 1 + p;
        for (i = 0; i < g_l; i++)
            if (g_rdif[i] != g_dif[p][i])
                return 10 + p;
        int r = 0;
        for (i = 0; i < g_l; i++) {
            if (a[i] > b[i])
                r = 1;
            else if (a[i] < b[i])
                r = -1;
        }
        if (r != g_cmp[p])
            return 20 + p;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_l = 37;
    init();
    compute();
    uint32_t cs = 0;
    for (int p = 0; p < NUM; p++) {
        for (int i = 0; i <= g_l; i++)
            cs = (cs << 1 | cs >> 31) ^ g_sum[p][i];
        for (int i = 0; i < g_l; i++)
            cs += g_dif[p][i];
        cs += (uint32_t)(g_cmp[p] + 1);
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return check();
}
