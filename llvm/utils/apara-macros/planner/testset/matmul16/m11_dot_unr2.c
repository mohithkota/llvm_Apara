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
    static uint16_t Bt[256];
    for (k = 0; k < 16; k++) for (j = 0; j < 16; j++) Bt[j*16+k] = B[k*16+j];
    for (i = 0; i < 16; i++) {
        ap_word a0 = ap_ld_be64(&A[i*16]), a1 = ap_ld_be64(&A[i*16+4]), a2 = ap_ld_be64(&A[i*16+8]), a3 = ap_ld_be64(&A[i*16+12]);
        _Pragma("clang loop unroll_count(2)")
        for (j = 0; j < 16; j++) {
            ap_word t = ap_dot_vi16(a0, ap_ld_be64(&Bt[j*16]));
            t = ap_dot_acc_vi16(t, a1, ap_ld_be64(&Bt[j*16+4]));
            t = ap_dot_acc_vi16(t, a2, ap_ld_be64(&Bt[j*16+8]));
            t = ap_dot_acc_vi16(t, a3, ap_ld_be64(&Bt[j*16+12]));
            C[i*16+j] = (uint16_t)t;
        }
    }
    results[0] = C[0];
    results[1] = C[17];
    results[2] = C[128];
    results[3] = C[255];
/* KERNEL END */
    return 0;
}
