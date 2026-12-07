#include <apara_c.h>
#include <stdint.h>
long long results[4];
uint16_t A[256], B[256], C[256];
int main(void) {
/* KERNEL BEGIN */
    int i, j, k;
    for (i = 0; i < 64; i++) {
        ap_st_u64(&A[4*i], (ap_word)0x0000000100020003LL);
        ap_st_u64(&B[4*i], (i & 1) ? (ap_word)0x0005000600070008LL : (ap_word)0x0001000200030004LL);
        ap_st_u64(&C[4*i], 0);
    }
    for (i = 0; i < 16; i++) {
        ap_word c0 = 0, c1 = 0, c2 = 0, c3 = 0;
        _Pragma("clang loop unroll(full)")
        for (k = 0; k < 16; k++) {
            ap_word s = (ap_word)A[i * 16 + k];
            c0 = ap_vadd_vi16(c0, ap_vmul_rep_vi16(ap_ld_be64(&B[k*16]), s));
            c1 = ap_vadd_vi16(c1, ap_vmul_rep_vi16(ap_ld_be64(&B[k*16+4]), s));
            c2 = ap_vadd_vi16(c2, ap_vmul_rep_vi16(ap_ld_be64(&B[k*16+8]), s));
            c3 = ap_vadd_vi16(c3, ap_vmul_rep_vi16(ap_ld_be64(&B[k*16+12]), s));
        }
        ap_st_u64(&C[i*16], c0); ap_st_u64(&C[i*16+4], c1); ap_st_u64(&C[i*16+8], c2); ap_st_u64(&C[i*16+12], c3);
    }
    results[0] = C[0];
    results[1] = C[17];
    results[2] = C[128];
    results[3] = C[255];
/* KERNEL END */
    return 0;
}
