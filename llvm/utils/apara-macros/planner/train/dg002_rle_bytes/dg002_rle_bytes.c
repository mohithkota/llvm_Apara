/* Run-length encoding of g_n input bytes into (value, count) pairs, runs capped at 255;
   checked against a run-end scanning encoder and by decoding back to the input. */
#include <stdint.h>

#define MAXN 600

uint8_t g_src[MAXN];
int32_t g_n;

uint8_t g_val[MAXN];
uint8_t g_cnt[MAXN];
int32_t g_nruns;
uint8_t g_rval[MAXN];
uint8_t g_rcnt[MAXN];
int32_t g_checksum;

int main(void)
{
    int32_t n = g_n;
    if (n < 0)
        n = 0;
    if (n > MAXN)
        n = MAXN;

/* KERNEL BEGIN */
    int32_t nr = 0;
    if (n > 0) {
        uint8_t cur = g_src[0];
        int32_t run = 1;
        for (int32_t i = 1; i < n; i++) {
            uint8_t c = g_src[i];
            if (c == cur && run < 255) {
                run++;
            } else {
                g_val[nr] = cur;
                g_cnt[nr] = (uint8_t)run;
                nr++;
                cur = c;
                run = 1;
            }
        }
        g_val[nr] = cur;
        g_cnt[nr] = (uint8_t)run;
        nr++;
    }
    g_nruns = nr;
/* KERNEL END */

    /* reference: find each run end, then emit it in chunks of at most 255 */
    int32_t rn = 0;
    int32_t s = 0;
    while (s < n) {
        int32_t e = s + 1;
        uint8_t rv = g_src[s];
        while (e < n && rv == g_src[e])
            e++;
        int32_t left = e - s;
        while (left > 0) {
            int32_t take = left > 255 ? 255 : left;
            g_rval[rn] = g_src[s];
            g_rcnt[rn] = (uint8_t)take;
            rn++;
            left -= take;
        }
        s = e;
    }

    if (rn != g_nruns)
        return 1;
    uint32_t cs = (uint32_t)rn;
    int32_t pos = 0;
    for (int32_t k = 0; k < rn; k++) {
        if (g_val[k] != g_rval[k] || g_cnt[k] != g_rcnt[k])
            return 2;
        for (int32_t j = 0; j < g_cnt[k]; j++) {
            if (pos >= n || g_src[pos] != g_val[k])
                return 3;
            pos++;
        }
        cs = cs * 257u + ((uint32_t)g_val[k] << 8) + g_cnt[k];
    }
    if (pos != n)
        return 4;
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    return 0;
}
