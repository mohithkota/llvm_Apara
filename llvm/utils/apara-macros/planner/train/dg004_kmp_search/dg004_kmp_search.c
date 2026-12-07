/* Knuth-Morris-Pratt search of a g_pn-byte pattern in a g_tn-byte text (overlapping matches);
   records the count and the first 64 match positions; checked against a naive search. */
#include <stdint.h>

#define MAXT 800
#define MAXP 16
#define MAXM 64

uint8_t g_text[MAXT];
int32_t g_tn;
uint8_t g_pat[MAXP];
int32_t g_pn;

int16_t g_fail[MAXP];
int16_t g_pos[MAXM];
int32_t g_nmatch;
int16_t g_rpos[MAXM];
int32_t g_checksum;

int main(void)
{
    int32_t tn = g_tn;
    int32_t pn = g_pn;
    if (tn < 0)
        tn = 0;
    if (tn > MAXT)
        tn = MAXT;
    if (pn < 1)
        pn = 1;
    if (pn > MAXP)
        pn = MAXP;

/* KERNEL BEGIN */
    g_fail[0] = 0;
    int32_t k = 0;
    for (int32_t i = 1; i < pn; i++) {
        uint8_t pc = g_pat[i];
        while (k > 0 && pc != g_pat[k])
            k = g_fail[k - 1];
        if (pc == g_pat[k])
            k++;
        g_fail[i] = (int16_t)k;
    }
    int32_t nm = 0;
    int32_t q = 0;
    for (int32_t i = 0; i < tn; i++) {
        uint8_t tc = g_text[i];
        while (q > 0 && tc != g_pat[q])
            q = g_fail[q - 1];
        if (tc == g_pat[q])
            q++;
        if (q == pn) {
            if (nm < MAXM)
                g_pos[nm] = (int16_t)(i - pn + 1);
            nm++;
            q = g_fail[q - 1];
        }
    }
    g_nmatch = nm;
/* KERNEL END */

    /* reference: naive comparison at every start position */
    int32_t rn = 0;
    int32_t s = 0;
    while (s + pn <= tn) {
        int32_t j = 0;
        while (j < pn) {
            if (g_text[s + j] != g_pat[j])
                break;
            j++;
        }
        if (j == pn) {
            if (rn < MAXM)
                g_rpos[rn] = (int16_t)s;
            rn++;
        }
        s++;
    }

    if (rn != g_nmatch)
        return 1;
    uint32_t cs = (uint32_t)rn;
    int32_t lim = rn < MAXM ? rn : MAXM;
    for (int32_t m = 0; m < lim; m++) {
        if (g_pos[m] != g_rpos[m])
            return 2;
        cs = cs * 1009u + (uint32_t)g_pos[m];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    return 0;
}
