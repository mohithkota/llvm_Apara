/* Single-source shortest paths on a 40-node directed graph with 200 weighted edges (edge list):
   Bellman-Ford relaxation with early exit. Checked against O(V^2) Dijkstra on an adjacency matrix
   that keeps the lightest parallel edge. */
#include <stdint.h>

#define V 40
#define E 200
#define INF 1000000
#define NOEDGE 32767

int16_t g_src[E];
int16_t g_dst[E];
int16_t g_wt[E];
int32_t g_dist[V];
int16_t g_mat[V * V];
int32_t g_rdist[V];
uint8_t g_done[V];
int32_t g_rounds;
int32_t g_checksum;

static void init(void)
{
    for (int k = 0; k < E; k++) {
        /* mostly short forward hops, listed with sources in falling order so that
           distances need several relaxation rounds to settle */
        int s = V - 1 - (k * 3) % V;
        int d = (s + 1 + (k * 13) % 5 + (k % 9 == 0 ? 7 : 0)) % V;
        if (d >= 35)
            d -= 5; /* nodes 35..39 get no incoming edges */
        g_src[k] = (int16_t)s;
        g_dst[k] = (int16_t)d;
        g_wt[k] = (int16_t)(1 + (k * 17) % 23);
    }
}

static void bellman_ford(void)
{
    for (int v = 0; v < V; v++)
        g_dist[v] = INF;
    g_dist[0] = 0;
    int rounds = 0;
    for (int r = 0; r < V - 1; r++) {
        int changed = 0;
        for (int k = 0; k < E; k++) {
            int32_t du = g_dist[g_src[k]];
            if (du != INF && du + g_wt[k] < g_dist[g_dst[k]]) {
                g_dist[g_dst[k]] = du + g_wt[k];
                changed = 1;
            }
        }
        rounds++;
        if (!changed)
            break;
    }
    g_rounds = rounds;
}

static int check(void)
{
    for (int i = 0; i < V * V; i++)
        g_mat[i] = NOEDGE;
    int k = E;
    while (k-- > 0) {
        int idx = g_src[k] * V + g_dst[k];
        if (g_wt[k] < g_mat[idx])
            g_mat[idx] = g_wt[k];
    }
    for (int v = 0; v < V; v++) {
        g_rdist[v] = INF;
        g_done[v] = 0;
    }
    g_rdist[0] = 0;
    for (int it = 0; it < V; it++) {
        int u = -1;
        for (int v = 0; v < V; v++)
            if (!g_done[v] && g_rdist[v] != INF && (u < 0 || g_rdist[v] < g_rdist[u]))
                u = v;
        if (u < 0)
            break;
        g_done[u] = 1;
        for (int v = 0; v < V; v++) {
            int w = g_mat[u * V + v];
            if (w != NOEDGE && g_rdist[u] + w < g_rdist[v])
                g_rdist[v] = g_rdist[u] + w;
        }
    }
    for (int v = 0; v < V; v++)
        if (g_rdist[v] != g_dist[v])
            return 1 + v;
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    bellman_ford();
    int32_t cs = g_rounds;
    for (int v = 0; v < V; v++)
        cs = (cs * 3 + (g_dist[v] == INF ? -1 : g_dist[v])) % 1000003;
    g_checksum = cs;
        /* KERNEL END */
return check();
}
