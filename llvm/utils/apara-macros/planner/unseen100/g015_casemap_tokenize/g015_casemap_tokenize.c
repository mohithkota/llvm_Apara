/* Byte-string processing on a uint8 text: map lower-case letters to upper case, split the text into
   tokens on ' ', ',' and ';', and sum the values of all-digit tokens (mod 10007).
   Checked by a run-time built 256-entry case table and a flag-driven tokenizer. */
#include <stdint.h>

#define N 900
#define MAXTOK (N / 2 + 1)

uint8_t g_text[N];
uint8_t g_up[N];
uint8_t g_tbl[256];
int16_t g_ts[MAXTOK];
int16_t g_tl[MAXTOK];
int16_t g_rs[MAXTOK];
int16_t g_rl[MAXTOK];
int32_t g_ntok;
int32_t g_numsum;
int32_t g_checksum;

static void init(void)
{
    /* words of 1..7 characters: all digits, all lower case, or mixed; then 1..2 separators */
    int i = 0, w = 0;
    while (i < N) {
        int kind = (w * 5 + 1) % 3;
        int len = 1 + (w * 7 + 3) % 7;
        for (int k = 0; k < len && i < N; k++, i++) {
            uint8_t c;
            if (kind == 0)
                c = (uint8_t)('0' + (i * 7 + k) % 10);
            else if (kind == 1)
                c = (uint8_t)('a' + (i * 5 + w) % 26);
            else if ((i + k) % 3 == 0)
                c = (uint8_t)('A' + (i * 3 + w) % 26);
            else if ((i + k) % 3 == 1)
                c = (uint8_t)('0' + i % 10);
            else
                c = (uint8_t)('a' + (w * 11 + k) % 26);
            g_text[i] = c;
        }
        int nsep = 1 + (w % 4 == 3);
        for (int k = 0; k < nsep && i < N; k++, i++)
            g_text[i] = (uint8_t)((w + k) % 3 == 0 ? ' ' : ((w + k) % 3 == 1 ? ',' : ';'));
        w++;
    }
}

static int is_sep(uint8_t c)
{
    return c == ' ' || c == ',' || c == ';';
}

static void compute(void)
{
    for (int i = 0; i < N; i++) {
        uint8_t c = g_text[i];
        g_up[i] = (c >= 'a' && c <= 'z') ? (uint8_t)(c - ('a' - 'A')) : c;
    }
    int nt = 0;
    int32_t sum = 0;
    int i = 0;
    while (i < N) {
        while (i < N && is_sep(g_text[i]))
            i++;
        if (i >= N)
            break;
        int start = i;
        int alldig = 1;
        int32_t val = 0;
        while (i < N && !is_sep(g_text[i])) {
            uint8_t c = g_text[i];
            if (c >= '0' && c <= '9')
                val = (val * 10 + (c - '0')) % 10007;
            else
                alldig = 0;
            i++;
        }
        g_ts[nt] = (int16_t)start;
        g_tl[nt] = (int16_t)(i - start);
        nt++;
        if (alldig)
            sum = (sum + val) % 10007;
    }
    g_ntok = nt;
    g_numsum = sum;
}

static int check(void)
{
    for (int c = 0; c < 256; c++)
        g_tbl[c] = (uint8_t)c;
    for (int k = 0; k < 26; k++)
        g_tbl['a' + k] = (uint8_t)('A' + k);
    for (int i = 0; i < N; i++)
        if (g_up[i] != g_tbl[g_text[i]])
            return 1;

    int nt = 0;
    int in_tok = 0;
    int32_t sum = 0, val = 0;
    int digits_only = 1;
    for (int i = 0; i <= N; i++) {
        int sep = (i == N) ? 1 : is_sep(g_text[i]);
        if (!sep && !in_tok) {
            in_tok = 1;
            g_rs[nt] = (int16_t)i;
            val = 0;
            digits_only = 1;
        }
        if (!sep) {
            unsigned d = (unsigned)g_text[i] - '0';
            if (d < 10)
                val = (val * 10 + (int32_t)d) % 10007;
            else
                digits_only = 0;
        }
        if (sep && in_tok) {
            in_tok = 0;
            g_rl[nt] = (int16_t)(i - g_rs[nt]);
            nt++;
            if (digits_only)
                sum = (sum + val) % 10007;
        }
    }
    if (nt != g_ntok)
        return 2;
    for (int t = 0; t < nt; t++)
        if (g_rs[t] != g_ts[t] || g_rl[t] != g_tl[t])
            return 3;
    if (sum != g_numsum)
        return 4;
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    compute();
    int32_t cs = g_ntok * 10007 + g_numsum;
    for (int i = 0; i < N; i++)
        cs += g_up[i] * (i % 3 + 1);
    g_checksum = cs;
        /* KERNEL END */
return check();
}
