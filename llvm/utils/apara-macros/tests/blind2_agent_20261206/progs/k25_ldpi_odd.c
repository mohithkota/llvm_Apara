#include <apara_c.h>
#define N 32
unsigned char B[N*8] __attribute__((aligned(8))); int W[N] __attribute__((aligned(8)));
long long r[12], ixr[12]; int n=8, c=0;
int main(void){
  for(int i=0;i<N*8;i++) B[i]=(unsigned char)(i*13+1); for(int i=0;i<N;i++) W[i]=i*i-100;
  long long ix=0;
  /* result ignored, only ix used */
  ap_ldpi_i32(W,&ix,1); ap_ldpi_i32(W,&ix,1); ap_ldpi_i32(W,&ix,3); r[0]=ix;
  long long ix2=(5LL<<32)|16; ap_word v=ap_ldpi_i32(W,&ix2,2); r[1]=v; ixr[1]=ix2;
  v=ap_ldpi_i32(W,&ix2,-1); r[2]=v; ixr[2]=ix2;
  long long ia=8, ib=8; ap_word x=ap_ldpi_u8(B,&ia,3), y=ap_ldpi_u8(B,&ib,3); r[3]=x+y*256; ixr[3]=ia^ib;
  long long ix3=40; ap_word s=0; int cnt=0;
  while(ix3>=0 && cnt<n){ s=ap_add_i64(s, ap_ldpi_u8(B,&ix3,-3)); cnt++; if((ix3>>32)!=0) break; } r[4]=s; ixr[4]=ix3; r[5]=cnt;
  long long ix4=0; s=0; for(int i=0;i<n;i++){ s=s*7+ap_ldpi_i8((signed char*)B,&ix4,5); } r[6]=s; ixr[6]=ix4;
  long long ix5=4*(N-1); s=0; for(int i=0;i<n;i++){ s^=ap_ldpi_i32(W,&ix5,-3); } r[7]=s; ixr[7]=ix5;
  long long ix6=0, ix7=0; for(int i=0;i<n;i++){ s+=ap_ldpi_i32(W,&ix6,1)*ap_ldpi_i32(W+8,&ix7,2); } r[8]=s; ixr[8]=ix6+ix7*3;
  return 0; }
