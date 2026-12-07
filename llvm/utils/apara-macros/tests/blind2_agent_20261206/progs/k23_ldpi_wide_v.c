#include <apara_c.h>
#define N 16
long long W[N] __attribute__((aligned(8))); unsigned short H[2*N] __attribute__((aligned(8)));
long long fw, bw, h1, h2, ix1, ix2, ix3, ix4; int n=N, st=1;
int main(void){
  for(int i=0;i<N;i++) W[i]=(long long)i*0x0101010101010101LL-5;
  for(int i=0;i<2*N;i++) H[i]=(unsigned short)(i*4099+7);
  long long ix=0; ap_word s=0;
  for(int i=0;i<n;i++) s=ap_xor_i64(s, ap_ldpi_i64(W,&ix,1)+i); fw=s; ix1=ix;
  ix=8*(N-1); s=0; for(int i=0;i<n;i++) s=ap_add_i64(s, ap_ldpi_u64(W,&ix,-1)); bw=s; ix2=ix;
  ix=0; s=0; for(int i=0;i<n;i++) s+=ap_ldpi_u16(H,&ix,2); h1=s; ix3=ix;
  ix=2*(2*N-1); s=0; for(int i=0;i<n;i++) s+=ap_ldpi_u16(H,&ix,-2); h2=s; ix4=ix;
  return 0; }
