#include <apara_c.h>
#define N 100
static volatile const int T[8]={3,-7,12,100,-100,55,-1,9};
int A[N] __attribute__((aligned(8))); int B[N] __attribute__((aligned(8))); int C1[N] __attribute__((aligned(8))); int C2[N] __attribute__((aligned(8)));
int C3[N] __attribute__((aligned(8)));
long long sm1, sm2; int n=N, m=77;
int main(void){
  for(int i=0;i<N;i++){ A[i]=T[i&7]*(i+1); B[i]=T[(i*3)&7]-i; }
  for(int i=0;i<n;i++) C1[i]=(int)ap_add_i32(ap_mul_i32(A[i],B[i]), A[i]);
  for(int i=0;i<N;i++) C2[i]=(int)((unsigned)A[i]*(unsigned)B[i]+(unsigned)A[i]);
  for(int i=0;i<m;i++) C3[i]=(int)ap_cmov_gt_i32(ap_sub_i32(A[i],B[i]), A[i], B[i]);   /* max */
  long long s=0; for(int i=0;i<n;i++) s=ap_add_i64(s,ap_ld_i32(&C1[i])); sm1=s;
  long long t=0; for(int i=0;i<N;i++) t+=C2[i]; sm2=t;
  return 0; }
