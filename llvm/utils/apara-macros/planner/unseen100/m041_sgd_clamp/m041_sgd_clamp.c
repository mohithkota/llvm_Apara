/* SGD on a quadratic loss: for 6 steps, grad = (w - target) * 3 + noise, w -= grad*lr/1024,
   then clamp w to [-2000, 2000]. int16 weights; reference runs element-outer, step-inner. */
#include <stdint.h>

#define N 400
#define STEPS 6
#define LR 150

int16_t W[N];
int16_t WR[N];
int16_t Target[N];
int32_t g_checksum;

static int32_t noise(int step, int i)
{
    return (step * 17 + i * 13) % 9 - 4;
}

static void sgd(void)
{
    for (int s = 0; s < STEPS; s++) {
        for (int i = 0; i < N; i++) {
            int32_t g = ((int32_t)W[i] - Target[i]) * 3 + noise(s, i);
            int32_t w = W[i] - g * LR / 1024;
            if (w > 2000) w = 2000;
            if (w < -2000) w = -2000;
            W[i] = (int16_t)w;
        }
    }
}

static void reference(void)
{
    int i = N;
    while (i > 0) {
        i--;
        int32_t w = WR[i];
        int s = 0;
        do {
            int32_t g = 3 * (w - Target[i]) + noise(s, i);
            int32_t step = (g * LR) / 1024;
            w = w - step;
            w = w < -2000 ? -2000 : w;
            w = w > 2000 ? 2000 : w;
            s++;
        } while (s < STEPS);
        WR[i] = (int16_t)w;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    for (int i = 0; i < N; i++) {
        W[i] = (int16_t)((i * 293 + 71) % 6001 - 3000);
        WR[i] = W[i];
        Target[i] = (int16_t)((i * 37 + 5) % 3001 - 1500);
    }
    sgd();
    reference();
    uint32_t cs = 0;
    for (int i = 0; i < N; i++) {
        if (W[i] != WR[i]) return 1;
        cs = cs * 31u + (uint32_t)(uint16_t)W[i];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
