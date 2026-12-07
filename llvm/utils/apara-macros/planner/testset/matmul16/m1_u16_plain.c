#include <apara_c.h>
#include <stdint.h>
long long results[4];
uint16_t A[256], B[256], C[256];
int main(void) {
/* KERNEL BEGIN */
    int i, j, k;
    for (i = 0; i < 256; i++) {
        A[i] = (uint16_t)(i & 3);
        B[i] = (uint16_t)((i & 7) + 1);
        C[i] = 0;
    }
    for (i = 0; i < 16; i++)
        for (k = 0; k < 16; k++) {
            int s = A[i * 16 + k];
            for (j = 0; j < 16; j++)
                C[i * 16 + j] += s * B[k * 16 + j];
        }
    results[0] = C[0];
    results[1] = C[17];
    results[2] = C[128];
    results[3] = C[255];
/* KERNEL END */
    return 0;
}
