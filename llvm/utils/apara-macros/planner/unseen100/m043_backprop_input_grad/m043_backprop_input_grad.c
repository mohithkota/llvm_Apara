/* Backward pass of a linear layer followed by ReLU: dX[b][i] = sum_o dY[b][o] * W[o][i],
   masked to zero where the forward pre-activation was <= 0, then scaled by 1/32. */
#include <stdint.h>

#define B 6
#define O 10
#define I 20

int16_t DY[B][O];
int8_t Wt[O][I];
int16_t Pre[B][I];
int32_t DX[B][I];
int32_t DXR[B][I];
int32_t g_checksum;

static void backward(void)
{
    for (int b = 0; b < B; b++)
        for (int i = 0; i < I; i++) {
            int32_t g = 0;
            if (Pre[b][i] > 0) {
                for (int o = 0; o < O; o++)
                    g += (int32_t)DY[b][o] * Wt[o][i];
            }
            DX[b][i] = g / 32;
        }
}

static void reference(void)
{
    int32_t acc[B][I];
    for (int b = 0; b < B; b++)
        for (int i = 0; i < I; i++)
            acc[b][i] = 0;
    for (int o = O - 1; o >= 0; o--)
        for (int b = 0; b < B; b++) {
            int32_t dy = DY[b][o];
            for (int i = 0; i < I; i++)
                acc[b][i] += dy * Wt[o][i];
        }
    int k = 0;
    while (k < B * I) {
        int b = k / I, i = k - b * I;
        int32_t m = Pre[b][i] > 0 ? 1 : 0;
        DXR[b][i] = (acc[b][i] * m) / 32;
        k++;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    for (int b = 0; b < B; b++) {
        for (int o = 0; o < O; o++)
            DY[b][o] = (int16_t)((b * 211 + o * 97 + 41) % 2001 - 1000);
        for (int i = 0; i < I; i++)
            Pre[b][i] = (int16_t)((b * 17 + i * 23 + 5) % 37 - 15);
    }
    for (int o = 0; o < O; o++)
        for (int i = 0; i < I; i++)
            Wt[o][i] = (int8_t)((o * 61 + i * 19 + 7) % 201 - 100);
    backward();
    reference();
    uint32_t cs = 0;
    for (int b = 0; b < B; b++)
        for (int i = 0; i < I; i++) {
            if (DX[b][i] != DXR[b][i]) return 1;
            cs = cs * 31u + (uint32_t)DX[b][i];
        }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
