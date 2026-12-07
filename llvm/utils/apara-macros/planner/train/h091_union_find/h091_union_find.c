/* Connected components of a 64-node graph from an edge list using union-find (path halving, smaller root wins).
   Reference propagates minimum labels over the edge list until nothing changes. */
#include <stdint.h>
#define NN 64
#define ME 200
uint8_t g_ea[ME];
uint8_t g_eb[ME];
int32_t g_ne;
uint8_t g_par[NN];
uint8_t g_label[NN];
uint8_t g_rlab[NN];
int32_t g_ncomp;
int32_t g_checksum;

int main(void)
{
    int32_t ne = g_ne;
    int32_t nc = 0;
    if (ne < 0) ne = 0;
    if (ne > ME) ne = ME;
/* KERNEL BEGIN */
    for (int32_t i = 0; i < NN; i++) g_par[i] = (uint8_t)i;
    for (int32_t e = 0; e < ne; e++) {
        int32_t a = g_ea[e] & (NN - 1), b = g_eb[e] & (NN - 1);
        while (g_par[a] != a) { g_par[a] = g_par[g_par[a]]; a = g_par[a]; }
        while (g_par[b] != b) { g_par[b] = g_par[g_par[b]]; b = g_par[b]; }
        if (a < b) g_par[b] = (uint8_t)a;
        else if (b < a) g_par[a] = (uint8_t)b;
    }
    for (int32_t i = 0; i < NN; i++) {
        int32_t x = i;
        while (g_par[x] != x) { g_par[x] = g_par[g_par[x]]; x = g_par[x]; }
        g_label[i] = (uint8_t)x;
        if (x == i) nc++;
    }
/* KERNEL END */
    g_ncomp = nc;
    {
        uint32_t cs = (uint32_t)nc;
        for (int32_t i = 0; i < NN; i++) cs = cs * 31u + g_label[i];
        g_checksum = (int32_t)(cs & 0x7fffffffu);
    }
    {
        int32_t changed = 1, k = 0;
        for (int32_t i = 0; i < NN; i++) g_rlab[i] = (uint8_t)i;
        while (changed) {
            changed = 0;
            for (int32_t e = ne - 1; e >= 0; e--) {
                int32_t a = g_ea[e] & (NN - 1), b = g_eb[e] & (NN - 1);
                int32_t m = g_rlab[a] < g_rlab[b] ? g_rlab[a] : g_rlab[b];
                if (g_rlab[a] != m) { g_rlab[a] = (uint8_t)m; changed = 1; }
                if (g_rlab[b] != m) { g_rlab[b] = (uint8_t)m; changed = 1; }
            }
        }
        for (k = 0; k < NN; k++)
            if (g_rlab[k] != g_label[k]) return 2;
    }
    return 0;
}
