#include <apara_c.h>
#define N 40
static volatile const short T[N+8]={10,-20,30,-40,50,-60,70,-80,90,-100,110,-120,130,-140,150,-160,170,-180,190,-200,210,-220,230,-240,250,-260,270,-280,290,-300,310,-320,330,-340,350,-360,370,-380,390,-400,1,2,3,4,5,6,7,8};
short S[N+8] __attribute__((aligned(8))); short O1[N] __attribute__((aligned(8))); short O2[N] __attribute__((aligned(8)));
short O3[N] __attribute__((aligned(8)));
int n=N;
int main(void){
  for(int i=0;i<N+8;i++) S[i]=T[i];
  /* 3-tap [1,2,1] on words aligned loads: out[i]=S[i]+2*S[i+1]+S[i+2], 4 lanes at a time using unaligned by shifting words */
  for(int i=0;i<n;i+=4){
    ap_word a=ap_ld_u64(&S[i]);
    ap_word b=ap_vadd_vi16(a, ap_ld_u64(&S[i+4]));
    ap_word c=ap_vmul_vi16(b, 0x0003000300030003LL);
    ap_word d=ap_vsub_vi16(c, a);
    ap_word e=ap_vadd_rep_vi16(d, 0x0000000000000005LL);
    ap_st_u64(&O1[i], e);
    ap_st_u64(&O3[i], ap_vmul_rep_vi16(ap_vsub_rep_vi16(a,0x0000000000000002LL), 0x0000000000000003LL));
  }
  for(int i=0;i<n;i+=4){ for(int k=0;k<4;k++){ short a=S[i+k], b=(short)(a+S[i+4+k]); short c=(short)(b*3); short d=(short)(c-a); O2[i+k]=(short)(d+5);} }
  return 0; }
