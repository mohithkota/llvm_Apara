/* 5x5 "same" conv on a 16x16 int16 image with reflect (mirror, no edge repeat) padding, int8 kernel, int32 output. */
#include <stdint.h>
#define N 16
#define K 5
#define R 2
int16_t g_img[N][N];
int8_t g_w[K][K];
int32_t g_out[N][N];
int32_t g_checksum;
static int refl(int i)
{
    if (i < 0) return -i;
    if (i >= N) return 2 * N - 2 - i;
    return i;
}
int main(void)
{
    /* KERNEL BEGIN */
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
            int32_t acc = 0;
            for (int ky = 0; ky < K; ky++)
                for (int kx = 0; kx < K; kx++)
                    acc += (int32_t)g_img[refl(y + ky - R)][refl(x + kx - R)] * g_w[ky][kx];
            g_out[y][x] = acc;
        }
    /* KERNEL END */
    uint32_t cs = 0;
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) cs = cs * 31u + (uint32_t)g_out[y][x];
    g_checksum = (int32_t)cs;
    int16_t pad[N + 2 * R][N + 2 * R];
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) pad[y + R][x + R] = g_img[y][x];
    for (int y = R; y < N + R; y++) {
        pad[y][1] = pad[y][3]; pad[y][0] = pad[y][4];
        pad[y][N + 2] = pad[y][N]; pad[y][N + 3] = pad[y][N - 1];
    }
    for (int x = 0; x < N + 2 * R; x++) {
        pad[1][x] = pad[3][x]; pad[0][x] = pad[4][x];
        pad[N + 2][x] = pad[N][x]; pad[N + 3][x] = pad[N - 1][x];
    }
    int bad = 0;
    for (int x = 0; x < N; x++)
        for (int y = 0; y < N; y++) {
            int32_t a = 0;
            const int8_t *wp = &g_w[0][0];
            for (int ky = 0; ky < K; ky++) {
                const int16_t *row = &pad[y + ky][x];
                for (int kx = 0; kx < K; kx++) a += (int32_t)row[kx] * *wp++;
            }
            if (a != g_out[y][x]) bad = 1 + ((y * N + x) % 100);
        }
    return bad;
}
