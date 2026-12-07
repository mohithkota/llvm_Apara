/* Union-find with path halving and union by size over N elements and M union operations
   (N and M from globals), then each element is labelled with the smallest member of its set.
   Checked against iterative min-label propagation over the edge list. */
#include <stdint.h>

#define MAXN 512
#define MAXM 720

int16_t g_par[MAXN];
int16_t g_size[MAXN];
int16_t g_ea[MAXM];
int16_t g_eb[MAXM];
int16_t g_minof[MAXN];
int16_t g_label[MAXN];
int16_t g_rlab[MAXN];
int32_t g_nsets;
int g_n;
int g_m;
int32_t g_checksum;

static void init(void)
{
    for (int k = 0; k < g_m; k++) {
        g_ea[k] = (int16_t)((k * 37 + 11) % g_n);
        g_eb[k] = (int16_t)((k * 91 + 5 + (k % 7) * 13) % g_n);
    }
}

static int find(int x)
{
    while (g_par[x] != x) {
        g_par[x] = g_par[g_par[x]];
        x = g_par[x];
    }
    return x;
}

static void compute(void)
{
    for (int i = 0; i < g_n; i++) {
        g_par[i] = (int16_t)i;
        g_size[i] = 1;
    }
    int nsets = g_n;
    for (int k = 0; k < g_m; k++) {
        int a = find(g_ea[k]);
        int b = find(g_eb[k]);
        if (a == b)
            continue;
        if (g_size[a] < g_size[b]) {
            int t = a;
            a = b;
            b = t;
        }
        g_par[b] = (int16_t)a;
        g_size[a] = (int16_t)(g_size[a] + g_size[b]);
        nsets--;
    }
    g_nsets = nsets;
    for (int i = 0; i < g_n; i++)
        g_minof[i] = (int16_t)g_n;
    for (int i = 0; i < g_n; i++) {
        int r = find(i);
        if (i < g_minof[r])
            g_minof[r] = (int16_t)i;
    }
    for (int i = 0; i < g_n; i++)
        g_label[i] = g_minof[find(i)];
}

static int check(void)
{
    int i = 0;
    while (i < g_n) {
        g_rlab[i] = (int16_t)i;
        i++;
    }
    int changed = 1;
    while (changed) {
        changed = 0;
        for (int k = g_m - 1; k >= 0; k--) {
            int a = g_ea[k], b = g_eb[k];
            int16_t m = g_rlab[a] < g_rlab[b] ? g_rlab[a] : g_rlab[b];
            if (g_rlab[a] != m) {
                g_rlab[a] = m;
                changed = 1;
            }
            if (g_rlab[b] != m) {
                g_rlab[b] = m;
                changed = 1;
            }
        }
    }
    int roots = 0;
    for (i = 0; i < g_n; i++) {
        if (g_rlab[i] != g_label[i])
            return 1;
        roots += g_rlab[i] == i;
    }
    return roots == g_nsets ? 0 : 2;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 500;
    g_m = 431;
    init();
    compute();
    int32_t cs = g_nsets;
    for (int i = 0; i < g_n; i++)
        cs += g_label[i] * (i % 11 + 1);
    g_checksum = cs;
        /* KERNEL END */
return check();
}
