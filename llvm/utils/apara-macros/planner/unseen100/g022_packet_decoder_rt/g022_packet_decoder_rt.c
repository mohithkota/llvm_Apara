/* Byte-stream packet decoder: frames are [0xA5][len][len payload bytes][xor of payload], len <= 16.
   A state machine (switch) validates frames, sums payloads and counts errors (stream length from a
   global). Checked by an index-based parser with nested loops. */
#include <stdint.h>

#define MAXS 2000
#define MAXPK 200
#define SYNC 0xA5
#define MAXLEN 16

enum { HUNT, LEN, PAY, CHK };

uint8_t g_s[MAXS];
int32_t g_psum[MAXPK];
int16_t g_plen[MAXPK];
int32_t g_rsum[MAXPK];
int16_t g_rlen[MAXPK];
int32_t g_npk;
int32_t g_nerr;
int g_n;
int32_t g_checksum;

static void init(void)
{
    int i = 0, f = 0;
    while (i < g_n) {
        int noise = (f * 7 + 3) % 4;
        for (int k = 0; k < noise && i < g_n; k++) {
            g_s[i] = (uint8_t)((i * 31 + f) & 0x7F);
            i++;
        }
        if (i < g_n)
            g_s[i++] = SYNC;
        int len = (f * 5 + 1) % 19; /* 17 and 18 are invalid lengths */
        if (i < g_n)
            g_s[i++] = (uint8_t)len;
        if (len > MAXLEN)
            len = 2; /* invalid frame: just some trailing bytes */
        uint8_t x = 0;
        for (int k = 0; k < len && i < g_n; k++) {
            uint8_t b = (uint8_t)((f * 13 + k * 29 + 1) & 0xFF);
            if (b == SYNC)
                b = 0x5A;
            g_s[i++] = b;
            x ^= b;
        }
        if (f % 9 == 4)
            x ^= 0x10; /* corrupted checksum */
        if (i < g_n)
            g_s[i++] = x;
        f++;
    }
}

static void decode(void)
{
    int state = HUNT;
    int len = 0, got = 0;
    int32_t sum = 0;
    uint8_t x = 0;
    int npk = 0, nerr = 0;
    for (int i = 0; i < g_n; i++) {
        uint8_t b = g_s[i];
        switch (state) {
        case HUNT:
            if (b == SYNC)
                state = LEN;
            break;
        case LEN:
            if (b > MAXLEN) {
                nerr++;
                state = HUNT;
            } else {
                len = b;
                got = 0;
                sum = 0;
                x = 0;
                state = len == 0 ? CHK : PAY;
            }
            break;
        case PAY:
            sum += b;
            x ^= b;
            got++;
            if (got == len)
                state = CHK;
            break;
        case CHK:
            if (b == x) {
                g_psum[npk] = sum;
                g_plen[npk] = (int16_t)len;
                npk++;
            } else {
                nerr++;
            }
            state = HUNT;
            break;
        default:
            state = HUNT;
            break;
        }
    }
    g_npk = npk;
    g_nerr = nerr;
}

static int check(void)
{
    int npk = 0, nerr = 0;
    int i = 0;
    while (i < g_n) {
        if (g_s[i] != SYNC) {
            i++;
            continue;
        }
        if (i + 1 >= g_n)
            break;
        int len = g_s[i + 1];
        if (len > MAXLEN) {
            nerr++;
            i += 2;
            continue;
        }
        if (i + 2 + len >= g_n)
            break;
        int32_t sum = 0;
        uint8_t x = 0;
        const uint8_t *p = &g_s[i + 2];
        for (int k = 0; k < len; k++) {
            sum += p[k];
            x ^= p[k];
        }
        if (p[len] == x) {
            g_rsum[npk] = sum;
            g_rlen[npk] = (int16_t)len;
            npk++;
        } else {
            nerr++;
        }
        i += 3 + len;
    }
    if (npk != g_npk)
        return 1;
    if (nerr != g_nerr)
        return 2;
    for (int k = 0; k < npk; k++)
        if (g_rsum[k] != g_psum[k] || g_rlen[k] != g_plen[k])
            return 3;
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 1777;
    init();
    decode();
    int32_t cs = g_npk * 1000 + g_nerr;
    for (int k = 0; k < g_npk; k++)
        cs += g_psum[k] ^ g_plen[k];
    g_checksum = cs;
        /* KERNEL END */
return check();
}
