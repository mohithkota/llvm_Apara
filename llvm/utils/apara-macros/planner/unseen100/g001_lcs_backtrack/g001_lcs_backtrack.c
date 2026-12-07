/* Longest common subsequence of two int16 sequences: prefix DP table plus backtrack to recover
   one LCS. Checked by a suffix-direction two-row DP (length) and a greedy subsequence test. */
#include <stdint.h>

#define NA 57
#define NB 40
#define WB (NB + 1)

int16_t g_a[NA];
int16_t g_b[NB];
uint8_t g_tab[(NA + 1) * WB];
int16_t g_lcs[NB];
int32_t g_len;
uint8_t g_s0[WB];
uint8_t g_s1[WB];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < NA; i++)
        g_a[i] = (int16_t)((i * 37 + 11) % 9 - 4);
    for (int j = 0; j < NB; j++)
        g_b[j] = (int16_t)((j * 23 + 5) % 9 - 4);
}

static void compute(void)
{
    for (int j = 0; j <= NB; j++)
        g_tab[j] = 0;
    for (int i = 1; i <= NA; i++) {
        g_tab[i * WB] = 0;
        for (int j = 1; j <= NB; j++) {
            if (g_a[i - 1] == g_b[j - 1]) {
                g_tab[i * WB + j] = (uint8_t)(g_tab[(i - 1) * WB + j - 1] + 1);
            } else {
                uint8_t up = g_tab[(i - 1) * WB + j];
                uint8_t lf = g_tab[i * WB + j - 1];
                g_tab[i * WB + j] = up >= lf ? up : lf;
            }
        }
    }
    int len = g_tab[NA * WB + NB];
    g_len = len;
    int i = NA, j = NB, k = len;
    while (i > 0 && j > 0) {
        if (g_a[i - 1] == g_b[j - 1]) {
            k--;
            g_lcs[k] = g_a[i - 1];
            i--;
            j--;
        } else if (g_tab[(i - 1) * WB + j] >= g_tab[i * WB + j - 1]) {
            i--;
        } else {
            j--;
        }
    }
}

/* LCS length over suffixes, walking both sequences from the end with two rows. */
static int ref_length(void)
{
    uint8_t *nxt = g_s0;
    uint8_t *cur = g_s1;
    for (int j = 0; j <= NB; j++)
        nxt[j] = 0;
    for (int i = NA - 1; i >= 0; i--) {
        cur[NB] = 0;
        for (int j = NB - 1; j >= 0; j--) {
            int v;
            if (g_a[i] == g_b[j])
                v = nxt[j + 1] + 1;
            else
                v = nxt[j] > cur[j + 1] ? nxt[j] : cur[j + 1];
            cur[j] = (uint8_t)v;
        }
        uint8_t *t = nxt;
        nxt = cur;
        cur = t;
    }
    return nxt[0];
}

static int is_subseq(const int16_t *s, int slen, const int16_t *seq, int n)
{
    int k = 0, i = 0;
    while (i < n && k < slen) {
        if (seq[i] == s[k])
            k++;
        i++;
    }
    return k == slen;
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    compute();
    int32_t cs = g_len * 1000;
    for (int k = 0; k < g_len; k++)
        cs += (g_lcs[k] + 5) * (k + 1);
    g_checksum = cs;
    if (ref_length() != g_len)
        return 1;
    if (!is_subseq(g_lcs, g_len, g_a, NA))
        return 2;
    if (!is_subseq(g_lcs, g_len, g_b, NB))
        return 3;
        /* KERNEL END */
return 0;
}
