#include <apara_c.h>
/* int8 conv-like: out[i] = clamp(((sum_j w[j]*x[i+j]) * M) >> S) with vector dot over 8-byte windows */
#define N 40
static volatile const signed char TX[48]={5,-9,12,100,-100,3,0,7,-8,9,10,-11,12,-13,14,-15,16,-17,18,-19,20,-21,22,-23,127,-128,64,-64,32,-32,16,-16,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
static volatile const signed char TW[8]={1,-2,3,-4,5,-6,7,-8};
signed char X[48] __attribute__((aligned(8))); signed char W[8] __attribute__((aligned(8)));
signed char O1[N] __attribute__((aligned(8))); signed char O2[N] __attribute__((aligned(8)));
int mul=37, shift=9, n=N; long long chk1,chk2;
int main(void){
  for(int i=0;i<48;i++) X[i]=TX[i]; for(int i=0;i<8;i++) W[i]=TW[i];
  ap_word w=ap_ld_be64(W);
  for(int i=0;i<n;i++){ unsigned long long xu=0; for(int j=0;j<8;j++) xu=(xu<<8)|(unsigned char)X[i+j]; ap_word xx=(ap_word)xu;   /* big-endian window gather, plain C */
    ap_word d=ap_dot_vi8(xx,w); ap_word q=ap_shr_i64(ap_mul_i64(d,mul),shift);
    q=ap_cmov_gt_i64(ap_sub_i64(q,127),127,q); q=ap_cmov_lt_i64(ap_add_i64(q,128),-128,q); ap_st_i8(&O1[i],q); }
  for(int i=0;i<N;i++){ long long d=0; for(int j=0;j<8;j++) d+=(long long)X[i+j]*W[j]; long long q=(d*mul)>>shift; if(q>127)q=127; if(q<-128)q=-128; O2[i]=(signed char)q; }
  long long a=0,b=0; for(int i=0;i<N;i++){ a=(long long)((unsigned long long)a*3+(unsigned long long)(long long)O1[i]); b=(long long)((unsigned long long)b*3+(unsigned long long)(long long)O2[i]); } chk1=a; chk2=b; return 0; }
