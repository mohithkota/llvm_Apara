/* Particles with integer positions and velocities in a box, reflecting off the walls, simulated
   for a number of steps (particle and step counts from globals), counting wall hits.
   Checked by a particle-outer / step-inner simulation with a different reflection formula. */
#include <stdint.h>

#define MAXP 64
#define XMAX 1000
#define YMAX 800

int32_t g_x[MAXP], g_y[MAXP];
int16_t g_vx[MAXP], g_vy[MAXP];
int32_t g_hits[MAXP];
int32_t g_rx[MAXP], g_ry[MAXP];
int16_t g_rvx[MAXP], g_rvy[MAXP];
int g_np;
int g_steps;
int32_t g_checksum;

static int16_t init_v(int i, int salt)
{
    int v = (i * salt + 3) % 15 - 7;
    return (int16_t)(v == 0 ? 5 : v);
}

static void init(void)
{
    for (int i = 0; i < g_np; i++) {
        g_x[i] = (i * 97 + 13) % (XMAX + 1);
        g_y[i] = (i * 61 + 29) % (YMAX + 1);
        g_vx[i] = init_v(i, 5);
        g_vy[i] = init_v(i, 11);
        g_hits[i] = 0;
        g_rx[i] = g_x[i];
        g_ry[i] = g_y[i];
        g_rvx[i] = g_vx[i];
        g_rvy[i] = g_vy[i];
    }
}

static void simulate(void)
{
    for (int s = 0; s < g_steps; s++) {
        for (int i = 0; i < g_np; i++) {
            int32_t x = g_x[i] + g_vx[i];
            int32_t y = g_y[i] + g_vy[i];
            if (x < 0) {
                x = -x;
                g_vx[i] = (int16_t)-g_vx[i];
                g_hits[i]++;
            } else if (x > XMAX) {
                x = 2 * XMAX - x;
                g_vx[i] = (int16_t)-g_vx[i];
                g_hits[i]++;
            }
            if (y < 0) {
                y = -y;
                g_vy[i] = (int16_t)-g_vy[i];
                g_hits[i]++;
            } else if (y > YMAX) {
                y = 2 * YMAX - y;
                g_vy[i] = (int16_t)-g_vy[i];
                g_hits[i]++;
            }
            /* every 50 steps gravity-like nudge on vy, kept within [-9, 9] */
            if (s % 50 == 49 && g_vy[i] < 9)
                g_vy[i]++;
            g_x[i] = x;
            g_y[i] = y;
        }
    }
}

/* reflect position p (velocity v already added) into [0, lim]; returns 1 when it bounced */
static int reflect(int32_t *p, int16_t *v, int32_t lim)
{
    int32_t q = *p;
    int32_t over = q > lim ? q - lim : (q < 0 ? q : 0);
    if (over == 0)
        return 0;
    *p = q - 2 * over;
    *v = (int16_t)(0 - *v);
    return 1;
}

static int check(void)
{
    int i = 0;
    while (i < g_np) {
        int32_t x = g_rx[i], y = g_ry[i];
        int16_t vx = g_rvx[i], vy = g_rvy[i];
        int32_t hits = 0;
        int s = 0;
        while (s < g_steps) {
            x += vx;
            y += vy;
            hits += reflect(&x, &vx, XMAX);
            hits += reflect(&y, &vy, YMAX);
            if ((s + 1) % 50 == 0 && vy < 9)
                vy++;
            s++;
        }
        if (x != g_x[i] || y != g_y[i])
            return 1;
        if (vx != g_vx[i] || vy != g_vy[i])
            return 2;
        if (hits != g_hits[i])
            return 3;
        i++;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_np = 50;
    g_steps = 200;
    init();
    simulate();
    int32_t cs = 0;
    for (int i = 0; i < g_np; i++)
        cs += g_x[i] * 3 + g_y[i] * 5 + g_hits[i] * 7 + g_vx[i] + g_vy[i];
    g_checksum = cs;
        /* KERNEL END */
return check();
}
