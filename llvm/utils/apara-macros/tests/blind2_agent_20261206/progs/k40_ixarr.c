#include <apara_c.h>
int W[32] __attribute__((aligned(8))); long long IX[4]; long long r[8]; int n=5;
int main(void){ for(int i=0;i<32;i++) W[i]=i*i-50; IX[0]=0; IX[1]=4*20; IX[2]=8; IX[3]=4*31;
  ap_word s=0;
  for(int i=0;i<n;i++){ s=ap_add_i64(s, ap_ldpi_i32(W,&IX[0],1)); s=ap_xor_i64(s, ap_ldpi_i32(W,&IX[1],-2)); if(i==2) continue; s=ap_add_i64(s,ap_ldpi_i32(W,&IX[2],3)); if(s<-100000) break; }
  r[0]=s; r[1]=IX[0]; r[2]=IX[1]; r[3]=IX[2];
  int i=0; ap_word t=0; again: t=ap_add_i64(t, ap_ldpi_i32(W,&IX[3],-1)); if(++i<6) goto again; r[4]=t; r[5]=IX[3];
  return 0; }
