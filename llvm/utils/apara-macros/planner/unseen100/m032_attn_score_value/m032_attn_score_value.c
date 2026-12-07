/* Attention output: O[i][d] = round(sum_j P[i][j] * V[j][d] / 256), where P holds uint8
   attention weights and V holds int16 values. Sequence length and head width from globals. */
#include <stdint.h>

#define MAXL 24
#define MAXD 16

int g_len;
int g_dim;
uint8_t P[MAXL][MAXL];
int16_t V[MAXL][MAXD];
int32_t O[MAXL][MAXD];
int32_t OR[MAXL][MAXD];
int32_t g_checksum;

static int32_t round_div256(int32_t a)
{
    if (a >= 0) return (a + 128) / 256;
    return -((-a + 128) / 256);
}

static void score_times_value(void)
{
    for (int i = 0; i < g_len; i++)
        for (int d = 0; d < g_dim; d++) {
            int32_t acc = 0;
            for (int j = 0; j < g_len; j++)
                acc += (int32_t)P[i][j] * V[j][d];
            O[i][d] = round_div256(acc);
        }
}

static void reference(void)
{
    for (int i = 0; i < g_len; i++) {
        int32_t row[MAXD];
        for (int d = 0; d < g_dim; d++) row[d] = 0;
        int j = 0;
        while (j < g_len) {
            int32_t p = P[i][j];
            const int16_t *vr = &V[j][0];
            for (int d = g_dim - 1; d >= 0; d--)
                row[d] += p * vr[d];
            j++;
        }
        for (int d = 0; d < g_dim; d++) {
            int32_t a = row[d];
            int32_t mag = a < 0 ? -a : a;
            int32_t q = (mag + 128) >> 8;
            OR[i][d] = a < 0 ? -q : q;
        }
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_len = 19;
    g_dim = 12;
    for (int i = 0; i < MAXL; i++)
        for (int j = 0; j < MAXL; j++)
            P[i][j] = (uint8_t)((i * 53 + j * 17 + 9) % 29);
    for (int j = 0; j < MAXL; j++)
        for (int d = 0; d < MAXD; d++)
            V[j][d] = (int16_t)((j * 131 + d * 71 + 13) % 2001 - 1000);
    score_times_value();
    reference();
    uint32_t cs = 0;
    for (int i = 0; i < g_len; i++)
        for (int d = 0; d < g_dim; d++) {
            if (O[i][d] != OR[i][d]) return 1;
            cs = cs * 31u + (uint32_t)O[i][d];
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
