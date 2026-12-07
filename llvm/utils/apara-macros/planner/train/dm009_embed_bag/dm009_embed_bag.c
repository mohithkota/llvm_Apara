/* Embedding-bag lookup: for each bag, sum the uint16 table rows selected by int32
   indices read from input data; out-of-range indices are skipped and counted.
   Fixed sizes. */
#include <stdint.h>

#define V 97
#define E 24
#define B 8
#define S 13

uint16_t g_table[V][E];
int32_t g_idx[B][S];

uint32_t g_bag[B][E];
uint32_t g_bagref[E][B];
int32_t g_skipped;
int32_t g_checksum;

int main(void)
{
    int32_t skipped = 0;

    /* KERNEL BEGIN */
    for (int b = 0; b < B; b++) {
        for (int e = 0; e < E; e++) g_bag[b][e] = 0;
        for (int s = 0; s < S; s++) {
            int32_t id = g_idx[b][s];
            if (id < 0 || id >= V) {
                skipped++;
                continue;
            }
            const uint16_t *row = g_table[id];
            for (int e = 0; e < E; e++)
                g_bag[b][e] += row[e];
        }
    }
    g_skipped = skipped;
    /* KERNEL END */

    /* reference: per embedding column, scan every index of every bag */
    int32_t skref = 0;
    const int32_t *ip = &g_idx[0][0];
    for (int k = 0; k < B * S; k++)
        if ((uint32_t)ip[k] >= (uint32_t)V) skref++;
    int e = E;
    while (e-- > 0) {
        int b = 0;
        while (b < B) {
            uint32_t acc = 0;
            int s = S - 1;
            while (s >= 0) {
                int32_t id = ip[b * S + s];
                if (id >= 0 && id < V) acc += g_table[id][e];
                s--;
            }
            g_bagref[e][b] = acc;
            b++;
        }
    }

    if (skref != g_skipped) return 11;
    uint32_t sum = (uint32_t)skref;
    for (int b = 0; b < B; b++)
        for (e = 0; e < E; e++) {
            if (g_bag[b][e] != g_bagref[e][b]) return 12;
            sum = sum * 1000003u + g_bag[b][e];
        }
    g_checksum = (int32_t)(sum & 0x7fffffffu);
    return 0;
}
