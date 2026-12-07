#include <apara_c.h>
#define N 48
static volatile const int TA[N]={0,1,-1,126,127,128,129,-127,-128,-129,-130,1000,-1000,5000,-5000,77,-77,300,-300,255,
 256,-255,-256,32767,-32768,100000,-100000,123456,-123456,64,-64,200,-200,90,-90,127,127,-128,-128,0,0,17,-17,
 1<<20,-(1<<20),99,-99,3};
int X[N]; signed char Y1[N]; signed char Y2[N]; long long sum1,sum2; int nloop=N; int bias=3;
int main(void){
  for(int i=0;i<N;i++) X[i]=TA[i];
  long long s1=0;
  for(int i=0;i<nloop;i++){
    ap_word v=ap_add_i32(X[i], bias);       /* i32 add */
    ap_word hi=ap_sub_i32(v,127);           /* v-127 >0 -> 127 */
    v=ap_cmov_gt_i32(hi,127,v);
    ap_word lo=ap_add_i32(v,128);           /* v+128 <0 -> -128 */
    v=ap_cmov_lt_i32(lo,-128,v);
    ap_st_i8(&Y1[i], v);
    s1+=ap_ld_i8(&Y1[i]);
  }
  sum1=s1;
  long long s2=0;
  for(int i=0;i<nloop;i++){ int v=X[i]+bias; if(v>127)v=127; if(v<-128)v=-128; Y2[i]=(signed char)v; s2+=v; }
  sum2=s2;
  return 0; }
