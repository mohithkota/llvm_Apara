/* Conway's game of life on a 24x24 torus for 30 generations, double-buffered uint8 grids with
   precomputed wrap-around neighbour indices and hand-written 8-neighbour sums. Checked against a
   second simulation that counts neighbours with 3x3 loops and modulo wrapping. */
#include <stdint.h>

#define W 24
#define H 24
#define GENS 30

uint8_t g_a[H * W];
uint8_t g_b[H * W];
uint8_t g_ra[H * W];
uint8_t g_rb[H * W];
int8_t g_xl[W], g_xr[W], g_yu[H], g_yd[H];
int32_t g_pop[GENS + 1];
int32_t g_checksum;

static void init(void)
{
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            uint8_t v = (uint8_t)(((x * 7 + y * 13 + x * y) % 5) < 2);
            g_a[y * W + x] = v;
            g_ra[y * W + x] = v;
        }
    for (int x = 0; x < W; x++) {
        g_xl[x] = (int8_t)(x == 0 ? W - 1 : x - 1);
        g_xr[x] = (int8_t)(x == W - 1 ? 0 : x + 1);
    }
    for (int y = 0; y < H; y++) {
        g_yu[y] = (int8_t)(y == 0 ? H - 1 : y - 1);
        g_yd[y] = (int8_t)(y == H - 1 ? 0 : y + 1);
    }
}

/* returns pointer parity: 0 if the final grid is in g_a */
static int run(void)
{
    uint8_t *cur = g_a, *nxt = g_b;
    int flip = 0;
    for (int g = 0; g < GENS; g++) {
        int pop = 0;
        for (int y = 0; y < H; y++) {
            const uint8_t *u = cur + g_yu[y] * W;
            const uint8_t *m = cur + y * W;
            const uint8_t *d = cur + g_yd[y] * W;
            for (int x = 0; x < W; x++) {
                int l = g_xl[x], r = g_xr[x];
                int n = u[l] + u[x] + u[r] + m[l] + m[r] + d[l] + d[x] + d[r];
                uint8_t alive = (uint8_t)(n == 3 || (n == 2 && m[x]));
                nxt[y * W + x] = alive;
                pop += alive;
            }
        }
        g_pop[g] = pop;
        uint8_t *t = cur;
        cur = nxt;
        nxt = t;
        flip = !flip;
    }
    return flip;
}

static int check(int flip)
{
    uint8_t *cur = g_ra, *nxt = g_rb;
    for (int g = 0; g < GENS; g++) {
        int pop = 0;
        for (int x = 0; x < W; x++)
            for (int y = 0; y < H; y++) {
                int n = 0;
                for (int dy = -1; dy <= 1; dy++)
                    for (int dx = -1; dx <= 1; dx++) {
                        if (dx == 0 && dy == 0)
                            continue;
                        n += cur[((y + dy + H) % H) * W + (x + dx + W) % W];
                    }
                int alive = cur[y * W + x] ? (n == 2 || n == 3) : (n == 3);
                nxt[y * W + x] = (uint8_t)alive;
                pop += alive;
            }
        if (pop != g_pop[g])
            return 1 + g;
        uint8_t *t = cur;
        cur = nxt;
        nxt = t;
    }
    const uint8_t *fin = flip ? g_b : g_a;
    for (int i = 0; i < W * H; i++)
        if (fin[i] != cur[i])
            return 50;
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    int flip = run();
    const uint8_t *fin = flip ? g_b : g_a;
    int32_t cs = 0;
    for (int g = 0; g < GENS; g++)
        cs += g_pop[g] * (g + 1);
    for (int i = 0; i < W * H; i++)
        cs += fin[i] * (i % 9);
    g_checksum = cs;
        /* KERNEL END */
return check(flip);
}
