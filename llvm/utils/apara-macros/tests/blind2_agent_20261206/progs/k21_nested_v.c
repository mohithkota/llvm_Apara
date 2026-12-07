#include <apara_c.h>
#define R 6
#define C 10
static volatile const short T[C]={5,-3,8,-1,12,7,-9,4,0,2};
short M[R][C] __attribute__((aligned(8))); short Mp[R][C+2] __attribute__((aligned(8)));
long long rows[R], cols[C], tot; int nr=R, nc=C, step=2;
int main(void){
  for(int i=0;i<R;i++) for(int j=0;j<C;j++){ M[i][j]=(short)(T[j]*(i+1)-j); }
  for(int i=0;i<nr;i++){ ap_word s=0; for(int j=0;j<nc;j++){ ap_word v=ap_ld_i16(&M[i][j]); if(j%step==0) s=ap_add_i64(s,v); else s=ap_sub_i64(s,ap_mul_i16(v,2)); } rows[i]=s; }
  for(int j=0;j<nc;j++){ ap_word s=0; for(int i=0;i<nr;i++) s=ap_cmov_gt_i16(M[i][j], ap_add_i64(s,M[i][j]), ap_sub_i64(s,1)); cols[j]=s; }
  long long t=0; for(int i=0;i<nr;i++) for(int j=0;j<nc;j++) t=ap_xor_i64(t, ap_shl_i64(ap_ld_i16(&M[i][j]), (i*j)&31)); tot=t;
  return 0; }
