#include <apara_c.h>
#define N 16
long long A[N] __attribute__((aligned(8))); long long out[8]; int n=N, z=0, k=2;
int main(void){
  for(int i=0;i<N;i++) A[i]=i*i+1;
  ap_word inv=0; long long t=0;
  for(int i=0;i<n;i++){ ap_word h=ap_mul_i64(A[k],A[k+1]);   /* loop invariant */
    ap_st_i64(&A[i], ap_add_i64(A[i], h)); t=ap_add_i64(t, ap_ld_i64(&A[k])); }   /* stores change A[k] */
  out[0]=t; out[1]=A[2]; out[2]=A[3];
  ap_word dead=ap_div_i64(5, 1); (void)dead;
  long long u=0; for(int i=0;i<n;i++){ ap_word q=ap_ld_i64(&A[i]); if(z){ u+=q; } else { u^=q; } } out[3]=u;
  for(int i=0;i<z;i++) out[4]+=ap_ld_i64(&A[i]);
  long long cur=A[0]; for(int i=0;i<n-1;i++){ cur=ap_cmov_gt_i64(ap_sub_i64(A[i+1],cur), A[i+1], cur); } out[5]=cur;
  return 0; }
