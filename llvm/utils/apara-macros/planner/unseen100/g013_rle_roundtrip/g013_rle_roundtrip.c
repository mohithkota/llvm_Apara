/* Run-length encoding of a uint8 buffer into (count, value) pairs with runs capped at 255,
   then decoding back. Checked by a second encoder written with a look-ahead while loop
   (streams must match) and by comparing the decoded buffer with the original. */
#include <stdint.h>

#define N 800

uint8_t g_src[N];
uint8_t g_enc[2 * N];
uint8_t g_dec[N];
uint8_t g_renc[2 * N];
int32_t g_elen;
int32_t g_checksum;

static void init(void)
{
    int i = 0, r = 0;
    while (i < N) {
        int len = 1 + (r * 29 + 3) % 17;
        if (r % 11 == 5)
            len = 300; /* one long run longer than 255 */
        uint8_t v = (uint8_t)((r * 53 + 7) % 6);
        for (int k = 0; k < len && i < N; k++)
            g_src[i++] = v;
        r++;
    }
}

static int encode(void)
{
    int o = 0;
    int i = 0;
    while (i < N) {
        uint8_t v = g_src[i];
        int cnt = 1;
        for (int j = i + 1; j < N && g_src[j] == v && cnt < 255; j++)
            cnt++;
        g_enc[o++] = (uint8_t)cnt;
        g_enc[o++] = v;
        i += cnt;
    }
    return o;
}

static int decode(int elen)
{
    int o = 0;
    for (int p = 0; p < elen; p += 2) {
        int cnt = g_enc[p];
        uint8_t v = g_enc[p + 1];
        for (int k = 0; k < cnt; k++) {
            if (o >= N)
                return -1;
            g_dec[o++] = v;
        }
    }
    return o;
}

static int ref_encode(void)
{
    int o = 0;
    int cnt = 0;
    uint8_t cur = 0;
    for (int i = 0; i < N; i++) {
        uint8_t v = g_src[i];
        if (cnt > 0 && (v != cur || cnt == 255)) {
            g_renc[o] = (uint8_t)cnt;
            g_renc[o + 1] = cur;
            o += 2;
            cnt = 0;
        }
        cur = v;
        cnt++;
    }
    g_renc[o] = (uint8_t)cnt;
    g_renc[o + 1] = cur;
    return o + 2;
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    int elen = encode();
    g_elen = elen;
    int dlen = decode(elen);
    uint32_t cs = (uint32_t)elen;
    for (int p = 0; p < elen; p++)
        cs = cs * 3u + g_enc[p];
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    if (dlen != N)
        return 1;
    for (int i = 0; i < N; i++)
        if (g_dec[i] != g_src[i])
            return 2;
    int rlen = ref_encode();
    if (rlen != elen)
        return 3;
    for (int p = 0; p < elen; p++)
        if (g_renc[p] != g_enc[p])
            return 4;
        /* KERNEL END */
return 0;
}
