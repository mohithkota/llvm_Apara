/* Running (prefix) minimum and maximum of int32 data plus sliding-window minimum of width WIN
   using a monotonic index deque. Checked by index-tracking prefix scans and direct window loops. */
#include <stdint.h>

#define N 1024
#define WIN 16

int32_t g_x[N];
int32_t g_pmin[N];
int32_t g_pmax[N];
int32_t g_wmin[N];
int16_t g_dq[N];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < N; i++) {
        int32_t base = (int32_t)((i * 2654435761u) % 200003u) - 100000;
        g_x[i] = base - i * 37;
    }
}

static void compute(void)
{
    int32_t mn = g_x[0], mx = g_x[0];
    for (int i = 0; i < N; i++) {
        if (g_x[i] < mn)
            mn = g_x[i];
        if (g_x[i] > mx)
            mx = g_x[i];
        g_pmin[i] = mn;
        g_pmax[i] = mx;
    }
    int head = 0, tail = 0;
    for (int i = 0; i < N; i++) {
        while (tail > head && g_x[g_dq[tail - 1]] >= g_x[i])
            tail--;
        g_dq[tail++] = (int16_t)i;
        if (g_dq[head] <= i - WIN)
            head++;
        if (i >= WIN - 1)
            g_wmin[i - WIN + 1] = g_x[g_dq[head]];
    }
}

static int check(void)
{
    int imin = 0, imax = 0;
    int i = 0;
    while (i < N) {
        if (g_x[i] < g_x[imin])
            imin = i;
        if (g_x[i] > g_x[imax])
            imax = i;
        if (g_pmin[i] != g_x[imin])
            return 1;
        if (g_pmax[i] != g_x[imax])
            return 2;
        i++;
    }
    for (int s = 0; s + WIN <= N; s++) {
        int32_t m = g_x[s + WIN - 1];
        for (int k = WIN - 2; k >= 0; k--)
            if (g_x[s + k] < m)
                m = g_x[s + k];
        if (m != g_wmin[s])
            return 3;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    compute();
    int32_t cs = 0;
    for (int i = 0; i < N; i++)
        cs += g_pmin[i] / 16 - g_pmax[i] / 16;
    for (int s = 0; s + WIN <= N; s++)
        cs ^= g_wmin[s];
    g_checksum = cs;
        /* KERNEL END */
return check();
}
