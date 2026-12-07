/* Gradient of a small linear layer over a mini-batch: dW[o][i] = sum_b err[b][o] * x[b][i]
   (sum of outer products of error and input) and db[o] = sum_b err[b][o].
   Batch, output and input sizes from globals. */
#include <stdint.h>

#define MAXB 8
#define MAXO 16
#define MAXI 32

int g_b, g_o, g_i;
int16_t Err[MAXB][MAXO];
int8_t Xin[MAXB][MAXI];
int32_t DW[MAXO][MAXI];
int32_t DB[MAXO];
int32_t DWR[MAXO][MAXI];
int32_t DBR[MAXO];
int32_t g_checksum;

static void grad(void)
{
    for (int o = 0; o < g_o; o++) {
        for (int i = 0; i < g_i; i++) {
            int32_t acc = 0;
            for (int b = 0; b < g_b; b++)
                acc += (int32_t)Err[b][o] * Xin[b][i];
            DW[o][i] = acc;
        }
        int32_t s = 0;
        for (int b = 0; b < g_b; b++) s += Err[b][o];
        DB[o] = s;
    }
}

static void reference(void)
{
    for (int o = 0; o < MAXO; o++) {
        DBR[o] = 0;
        for (int i = 0; i < MAXI; i++) DWR[o][i] = 0;
    }
    int b = 0;
    while (b < g_b) {
        for (int o = 0; o < g_o; o++) {
            int32_t e = Err[b][o];
            DBR[o] += e;
            int32_t *row = DWR[o];
            for (int i = g_i - 1; i >= 0; i--)
                row[i] += e * Xin[b][i];
        }
        b++;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_b = 5;
    g_o = 9;
    g_i = 27;
    for (int b = 0; b < MAXB; b++) {
        for (int o = 0; o < MAXO; o++)
            Err[b][o] = (int16_t)((b * 151 + o * 67 + 19) % 1201 - 600);
        for (int i = 0; i < MAXI; i++)
            Xin[b][i] = (int8_t)((b * 43 + i * 29 + 5) % 255 - 127);
    }
    grad();
    reference();
    uint32_t cs = 0;
    for (int o = 0; o < g_o; o++) {
        if (DB[o] != DBR[o]) return 2;
        cs = cs * 31u + (uint32_t)DB[o];
        for (int i = 0; i < g_i; i++) {
            if (DW[o][i] != DWR[o][i]) return 1;
            cs = cs * 31u + (uint32_t)DW[o][i];
        }
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
