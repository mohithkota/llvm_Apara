#include <apara_c.h>
#define N 64
static volatile const unsigned char T[16]={5,200,13,77,255,0,128,64,31,99,180,7,42,250,3,111};
unsigned char D[N] __attribute__((aligned(8))); long long r1,r2,r3,r4; int thr=100; int n=N; int lim=2000;
int main(void){
  for(int i=0;i<N;i++) D[i]=(unsigned char)(T[i&15]^(i>>4));
  long long s=0; int c=0;
  for(int i=0;i<n;i++){ ap_word v=ap_ld_u8(&D[i]);
    if(v>thr){ s=ap_add_i64(s, ap_mul_u8(v,3)); c++; } else { s=ap_sub_i64(s, ap_xor_i64(v,0x55)); }
  } r1=s; r2=c;
  long long t=0; int i=0; ap_word acc=0;
  while(acc<lim && i<n){ acc=ap_add_i64(acc, ap_ld_u8(&D[i])); i++; if(i&1) t=ap_add_i64(t,i); } r3=acc; r4=t*1000+i;
  return 0; }
