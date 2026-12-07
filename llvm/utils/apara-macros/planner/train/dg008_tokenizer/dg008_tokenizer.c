/* State-machine tokenizer over g_len input bytes: numbers (value mod 65536), identifiers (hash),
   punctuation (with ==, <=, >=, != as one token); checked against a scan-per-token tokenizer. */
#include <stdint.h>

#define MAXLEN 700
#define MAXTOK 256

#define TK_NUM 1
#define TK_ID 2
#define TK_PUNCT 3

uint8_t g_src[MAXLEN];
int32_t g_len;

uint8_t g_kind[MAXTOK];
uint16_t g_tval[MAXTOK];
int32_t g_ntok;
uint8_t g_rkind[MAXTOK];
uint16_t g_rtval[MAXTOK];
int32_t g_checksum;

static int32_t char_class(int32_t c)
{
    if (c == 0 || c == 32 || c == 9 || c == 10 || c == 13)
        return 0;
    if (c >= 48 && c <= 57)
        return 1;
    if ((c >= 97 && c <= 122) || (c >= 65 && c <= 90) || c == 95)
        return 2;
    return 3;
}

int main(void)
{
    int32_t len = g_len;
    if (len < 0)
        len = 0;
    if (len > MAXLEN)
        len = MAXLEN;

/* KERNEL BEGIN */
    int32_t state = 0;
    uint32_t acc = 0;
    int32_t nt = 0;
    int32_t i = 0;
    while (i <= len) {
        int32_t c = (i < len) ? g_src[i] : 0;
        int32_t cls = char_class(c);
        int32_t emit_kind = 0;
        uint32_t emit_val = 0;
        int32_t advance = 1;
        switch (state) {
        case 0:
            if (cls == 1) {
                acc = (uint32_t)(c - 48);
                state = 1;
            } else if (cls == 2) {
                acc = (uint32_t)c;
                state = 2;
            } else if (cls == 3) {
                int32_t nx = (i + 1 < len) ? g_src[i + 1] : 0;
                emit_kind = TK_PUNCT;
                if (nx == 61 && (c == 61 || c == 60 || c == 62 || c == 33)) {
                    emit_val = (uint32_t)c * 256u + (uint32_t)61;
                    advance = 2;
                } else {
                    emit_val = (uint32_t)c;
                }
            }
            break;
        case 1:
            if (cls == 1) {
                acc = (acc * 10u + (uint32_t)(c - 48)) & 0xFFFFu;
            } else {
                emit_kind = TK_NUM;
                emit_val = acc;
                state = 0;
                advance = 0;
            }
            break;
        default:
            if (cls == 1 || cls == 2) {
                acc = (acc * 31u + (uint32_t)c) & 0xFFFFu;
            } else {
                emit_kind = TK_ID;
                emit_val = acc;
                state = 0;
                advance = 0;
            }
            break;
        }
        if (emit_kind != 0) {
            if (nt < MAXTOK) {
                g_kind[nt] = (uint8_t)emit_kind;
                g_tval[nt] = (uint16_t)emit_val;
            }
            nt++;
        }
        i += advance;
    }
    g_ntok = nt;
/* KERNEL END */

    /* reference: one inner scan loop per token */
    int32_t rn = 0;
    int32_t p = 0;
    for (;;) {
        while (p < len && char_class(g_src[p]) == 0)
            p++;
        if (p >= len)
            break;
        uint8_t c = g_src[p];
        uint8_t kind;
        uint32_t val;
        if (c >= 48 && c <= 57) {
            kind = TK_NUM;
            val = 0;
            while (p < len && g_src[p] >= 48 && g_src[p] <= 57) {
                val = (val * 10u + (uint32_t)(g_src[p] - 48)) % 65536u;
                p++;
            }
        } else if (char_class(c) == 2) {
            kind = TK_ID;
            val = 0;
            while (p < len && (char_class(g_src[p]) == 1 || char_class(g_src[p]) == 2)) {
                val = ((val << 5) - val + g_src[p]) % 65536u;
                p++;
            }
        } else {
            kind = TK_PUNCT;
            val = c;
            p++;
            if (p < len) {
                uint8_t nx = g_src[p];
                if (nx == 61 && (c == 61 || c == 60 || c == 62 || c == 33)) {
                    val = ((uint32_t)c << 8) | 61;
                    p++;
                }
            }
        }
        if (rn < MAXTOK) {
            g_rkind[rn] = kind;
            g_rtval[rn] = (uint16_t)val;
        }
        rn++;
    }

    if (rn != g_ntok)
        return 1;
    uint32_t cs = (uint32_t)rn;
    int32_t lim = rn < MAXTOK ? rn : MAXTOK;
    for (int32_t k = 0; k < lim; k++) {
        if (g_kind[k] != g_rkind[k])
            return 2;
        if (g_tval[k] != g_rtval[k])
            return 3;
        cs = cs * 131u + ((uint32_t)g_kind[k] << 16) + g_tval[k];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    return 0;
}
