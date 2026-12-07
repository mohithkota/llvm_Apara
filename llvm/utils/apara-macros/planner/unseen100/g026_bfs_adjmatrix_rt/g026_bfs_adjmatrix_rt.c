/* Breadth-first search distances from node 0 on a directed graph stored as a uint8 adjacency matrix,
   using an explicit queue array (node count from a global; unreachable = -1). Checked against
   repeated column-order relaxation until nothing changes. */
#include <stdint.h>

#define MAXV 60

uint8_t g_adj[MAXV * MAXV];
int16_t g_dist[MAXV];
int16_t g_queue[MAXV];
int16_t g_rdist[MAXV];
int32_t g_reach;
int g_nv;
int32_t g_checksum;

static void init(void)
{
    int n = g_nv;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int same = (i < 48) == (j < 48);
            int e = (i * 31 + j * 17) % 29 == 0 || (j == i + 1 && i % 9 != 8);
            g_adj[i * n + j] = (uint8_t)(same && e && i != j);
        }
    }
}

static void bfs(void)
{
    int n = g_nv;
    for (int v = 0; v < n; v++)
        g_dist[v] = -1;
    int head = 0, tail = 0;
    g_dist[0] = 0;
    g_queue[tail++] = 0;
    while (head < tail) {
        int u = g_queue[head++];
        const uint8_t *row = &g_adj[u * n];
        for (int v = 0; v < n; v++) {
            if (row[v] && g_dist[v] < 0) {
                g_dist[v] = (int16_t)(g_dist[u] + 1);
                g_queue[tail++] = (int16_t)v;
            }
        }
    }
    g_reach = tail;
}

static int check(void)
{
    int n = g_nv;
    const int16_t INF = 10000;
    for (int v = 0; v < n; v++)
        g_rdist[v] = INF;
    g_rdist[0] = 0;
    int changed = 1;
    while (changed) {
        changed = 0;
        for (int v = 0; v < n; v++) {
            for (int u = 0; u < n; u++) {
                if (g_adj[u * n + v] && g_rdist[u] != INF && g_rdist[u] + 1 < g_rdist[v]) {
                    g_rdist[v] = (int16_t)(g_rdist[u] + 1);
                    changed = 1;
                }
            }
        }
    }
    int reach = 0;
    for (int v = 0; v < n; v++) {
        int16_t want = g_rdist[v] == INF ? -1 : g_rdist[v];
        if (want != g_dist[v])
            return 1;
        reach += want >= 0;
    }
    return reach == g_reach ? 0 : 2;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_nv = 53;
    init();
    bfs();
    int32_t cs = g_reach * 1000;
    for (int v = 0; v < g_nv; v++)
        cs += (g_dist[v] + 1) * (v + 1);
    g_checksum = cs;
        /* KERNEL END */
return check();
}
