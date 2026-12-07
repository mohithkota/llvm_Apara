#include <apara_c.h>
int W[16] __attribute__((aligned(8))); long long r[4], ixr; int st=2;
int main(void){ for(int i=0;i<16;i++) W[i]=i*7-30;
  long long ix=0; ap_word s=0; for(int i=0;i<6;i++){ s=ap_add_i64(s, ap_ldpi_i32(W,&ix,st)); } r[0]=s; ixr=ix; return 0; }
