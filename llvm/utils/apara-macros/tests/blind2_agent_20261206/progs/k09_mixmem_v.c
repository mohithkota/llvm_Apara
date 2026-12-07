#include <apara_c.h>
#define N 24
static volatile const int T[N]={7,-3,100000,-100000,5,0,-1,1,65535,-65536,123,-456,789,-1011,2,4,8,16,32,64,-128,255,-255,13};
int W[N] __attribute__((aligned(8))); short H[2*N] __attribute__((aligned(8))); unsigned char B[4*N] __attribute__((aligned(8)));
long long r1,r2,r3,r4,r5; int n=N, k=3;
int main(void){
  for(int i=0;i<N;i++) W[i]=T[i];
  for(int i=0;i<n;i++) ap_st_i32(&W[i], ap_add_i32(W[i], i*k));       /* store macro, read C */
  long long s=0; for(int i=0;i<n;i++) s+=W[i]; r1=s;
  for(int i=0;i<n;i++) W[i]=W[i]*2+1;                                 /* store C, read macro */
  s=0; for(int i=0;i<n;i++) s=ap_add_i64(s,ap_ld_i32(&W[i])); r2=s;
  for(int i=0;i<2*n;i++) ap_st_i16(&H[i], i*1111-20000);
  s=0; for(int i=0;i<2*n;i++) s+=H[i]^i; r3=s;
  for(int i=0;i<4*n;i++) B[i]=(unsigned char)(i*37);
  s=0; for(int i=0;i<n;i++){ s+= ap_ld_u8(&B[i*4+k])*(ap_ld_u8(&B[i*4]));} r4=s;
  /* 16/32-byte aliasing through different widths */
  for(int i=0;i<n/2;i++) ap_st_u64((char*)W+8*i, ap_ld_be64((char*)W+8*i));
  s=0; for(int i=0;i<n;i++) s+=W[i]*(long long)(i+1); r5=s;
  return 0; }
