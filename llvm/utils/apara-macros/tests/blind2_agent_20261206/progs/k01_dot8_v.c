#include <apara_c.h>
#define N 64
static volatile const signed char TA[N]={3,-5,7,100,-128,127,0,1,-1,2,9,-9,33,-44,55,-66,1,2,3,4,5,6,7,8,-8,-7,-6,-5,-4,-3,-2,-1,
 10,20,30,40,50,60,70,80,-10,-20,-30,-40,-50,-60,-70,-80,127,127,127,127,-128,-128,-128,-128,5,5,5,5,0,0,1,1};
static volatile const signed char TB[N]={1,2,3,4,5,6,7,8,-1,-2,-3,-4,-5,-6,-7,-8,127,-128,127,-128,0,1,2,3,9,8,7,6,5,4,3,2,
 -3,-3,-3,-3,4,4,4,4,100,-100,100,-100,11,12,13,14,127,127,-128,-128,127,-128,127,-128,1,0,1,0,2,2,2,2};
signed char A[N] __attribute__((aligned(8))); signed char B[N] __attribute__((aligned(8)));
long long r_mac, r_plain, r_acc;
int n_run = 64;
int main(void){
  for(int i=0;i<N;i++){A[i]=TA[i];B[i]=TB[i];}
  ap_word acc=0;
  for(int i=0;i<n_run;i+=8){ acc=ap_dot_acc_vi8(acc, ap_ld_be64(A+i), ap_ld_be64(B+i)); }
  r_mac=acc;
  long long s=0; for(int i=0;i<n_run;i++) s+=(long long)A[i]*B[i];
  r_plain=s;
  ap_word a2=0; for(int i=0;i<n_run;i+=8) a2+=ap_dot_vi8(ap_ld_be64(A+i), ap_ld_be64(B+i));
  r_acc=a2;
  return 0;
}
