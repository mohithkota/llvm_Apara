/* Embedding lookup: gather rows of an int8 table for a token sequence (indices always in range),
   then a weighted bag-of-embeddings sum per dimension with position weights.
   Token count from a global. */
#include <stdint.h>

#define VOCAB 64
#define DIM 16
#define MAXT 64

int g_ntok;
int8_t Table[VOCAB][DIM];
uint8_t Tok[MAXT];
int8_t Emb[MAXT][DIM];
int32_t Bag[DIM];
int32_t BagR[DIM];
int32_t g_checksum;

static void gather(void)
{
    for (int t = 0; t < g_ntok; t++) {
        int id = Tok[t];
        for (int d = 0; d < DIM; d++)
            Emb[t][d] = Table[id][d];
    }
    for (int d = 0; d < DIM; d++) Bag[d] = 0;
    for (int t = 0; t < g_ntok; t++) {
        int32_t wgt = 1 + (t % 4);
        for (int d = 0; d < DIM; d++)
            Bag[d] += wgt * Emb[t][d];
    }
}

static int reference(void)
{
    for (int d = DIM - 1; d >= 0; d--) {
        int32_t s = 0;
        int t = 0;
        while (t < g_ntok) {
            const int8_t *row = Table[Tok[t]];
            if (Emb[t][d] != row[d]) return 3;
            s += row[d] * ((t & 3) + 1);
            t++;
        }
        BagR[d] = s;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_ntok = 40;
    for (int v = 0; v < VOCAB; v++)
        for (int d = 0; d < DIM; d++)
            Table[v][d] = (int8_t)((v * 71 + d * 23 + 9) % 255 - 127);
    for (int t = 0; t < MAXT; t++)
        Tok[t] = (uint8_t)((t * 29 + 7) % VOCAB);
    gather();
    int rc = reference();
    if (rc) return rc;
    uint32_t cs = 0;
    for (int d = 0; d < DIM; d++) {
        if (Bag[d] != BagR[d]) return 1;
        cs = cs * 31u + (uint32_t)Bag[d];
    }
    for (int t = 0; t < g_ntok; t++)
        cs = cs * 31u + (uint32_t)(uint8_t)Emb[t][t % DIM];
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
