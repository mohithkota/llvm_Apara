/* Elman RNN over a short sequence in integer arithmetic: h_t = htanh(sat((Wx*x_t + Wh*h_{t-1})/64 + b))
   with a piecewise-linear tanh approximation in Q8 (range +-256). Sequence length from a global. */
#include <stdint.h>

#define MAXT 16
#define H 12
#define IN 6

int g_steps;
int8_t Xs[MAXT][IN];
int8_t Wx[H][IN];
int8_t Wh[H][H];
int16_t Bias[H];
int16_t Hs[MAXT + 1][H];
int16_t HsR[MAXT + 1][H];
int32_t g_checksum;

static int32_t tanh_q8(int32_t v)
{
    if (v >= 512) return 256;
    if (v <= -512) return -256;
    if (v > 128) return 128 + (v - 128) / 3;
    if (v < -128) return -128 + (v + 128) / 3;
    return v;
}

static void rnn(void)
{
    for (int j = 0; j < H; j++) Hs[0][j] = 0;
    for (int t = 0; t < g_steps; t++) {
        for (int j = 0; j < H; j++) {
            int32_t a = 0;
            for (int k = 0; k < IN; k++)
                a += (int32_t)Wx[j][k] * Xs[t][k] * 4;
            for (int k = 0; k < H; k++)
                a += (int32_t)Wh[j][k] * Hs[t][k];
            int32_t pre = a / 64 + Bias[j];
            if (pre > 30000) pre = 30000;
            if (pre < -30000) pre = -30000;
            Hs[t + 1][j] = (int16_t)tanh_q8(pre);
        }
    }
}

static void reference(void)
{
    int t = 0;
    for (int j = H - 1; j >= 0; j--) HsR[0][j] = 0;
    while (t < g_steps) {
        int32_t inpart[H], recpart[H];
        for (int j = 0; j < H; j++) { inpart[j] = 0; recpart[j] = 0; }
        for (int k = IN - 1; k >= 0; k--) {
            int32_t x4 = Xs[t][k] * 4;
            for (int j = 0; j < H; j++)
                inpart[j] += Wx[j][k] * x4;
        }
        for (int k = 0; k < H; k++) {
            int32_t hv = HsR[t][k];
            for (int j = H - 1; j >= 0; j--)
                recpart[j] += Wh[j][k] * hv;
        }
        for (int j = 0; j < H; j++) {
            int32_t p = (inpart[j] + recpart[j]) / 64 + Bias[j];
            p = p > 30000 ? 30000 : (p < -30000 ? -30000 : p);
            int32_t mag = p < 0 ? -p : p;
            int32_t y;
            if (mag >= 512) y = 256;
            else if (mag > 128) y = 128 + (mag - 128) / 3;
            else y = mag;
            HsR[t + 1][j] = (int16_t)(p < 0 ? -y : y);
        }
        t++;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_steps = 11;
    for (int t = 0; t < MAXT; t++)
        for (int k = 0; k < IN; k++)
            Xs[t][k] = (int8_t)((t * 47 + k * 31 + 9) % 255 - 127);
    for (int j = 0; j < H; j++) {
        for (int k = 0; k < IN; k++)
            Wx[j][k] = (int8_t)((j * 19 + k * 23 + 4) % 61 - 30);
        for (int k = 0; k < H; k++)
            Wh[j][k] = (int8_t)((j * 29 + k * 13 + 7) % 41 - 20);
        Bias[j] = (int16_t)((j * 37) % 101 - 50);
    }
    rnn();
    reference();
    uint32_t cs = 0;
    for (int t = 1; t <= g_steps; t++)
        for (int j = 0; j < H; j++) {
            if (Hs[t][j] != HsR[t][j]) return 1;
            cs = cs * 31u + (uint32_t)(uint16_t)Hs[t][j];
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
