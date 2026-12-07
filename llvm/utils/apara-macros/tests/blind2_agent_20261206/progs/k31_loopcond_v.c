#include <apara_c.h>
unsigned char D[64] __attribute__((aligned(8))); long long r1,r2,r3,r4; int lim=50;
int main(void){
  for(int i=0;i<64;i++) D[i]=(unsigned char)(i*i+3);
  /* find first position where running sum of bytes passes limit; condition produced by macro */
  ap_word s=0; int i=0;
  while(ap_cmov_le_i64(ap_sub_i64(s,lim*50), 1, 0)){ s=ap_add_i64(s, ap_ld_u8(&D[i&63])); i++; if(i>200) break; }
  r1=i; r2=s;
  /* for loop with macro in increment */
  long long x=1; int c=0; for(ap_word j=3; ap_slice(j,63,10)==0; j=ap_shl_i64(j,1)) { x=ap_mul_i64(x,j); c++; } r3=x; r4=c;
  return 0; }
