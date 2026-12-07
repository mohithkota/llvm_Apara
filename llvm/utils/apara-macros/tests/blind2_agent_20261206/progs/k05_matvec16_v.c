#include <apara_c.h>
#define R 8
#define C 16
static volatile const short TM[R*C]={
1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16, -1,-2,-3,-4,-5,-6,-7,-8,-9,-10,-11,-12,-13,-14,-15,-16,
100,-100,200,-200,300,-300,400,-400,500,-500,600,-600,700,-700,800,-800, 32767,-32768,32767,-32768,1,1,1,1,0,0,0,0,5,5,5,5,
7,7,7,7,8,8,8,8,9,9,9,9,10,10,10,10, 3,1,4,1,5,9,2,6,5,3,5,8,9,7,9,3, 2,7,1,8,2,8,1,8,2,8,4,5,9,0,4,5,
-5,5,-5,5,-5,5,-5,5,-5,5,-5,5,-5,5,-5,5};
static volatile const short TV[C]={1,-1,2,-2,3,-3,4,-4,1000,-1000,30000,-30000,5,6,7,8};
short M[R*C] __attribute__((aligned(8))); short V[C] __attribute__((aligned(8)));
long long Y1[R], Y2[R], Y3[R]; int nr=R;
int main(void){
  for(int i=0;i<R*C;i++) M[i]=TM[i]; for(int i=0;i<C;i++) V[i]=TV[i];
  for(int r=0;r<nr;r++){ ap_word acc=0;
    for(int c=0;c<C;c+=4) acc=ap_dot_acc_vi16(acc, ap_ld_be64(&M[r*C+c]), ap_ld_be64(&V[c]));
    Y1[r]=acc; }
  for(int r=0;r<R;r++){ long long s=0; for(int c=0;c<C;c++) s+=(long long)M[r*C+c]*V[c]; Y2[r]=s; }
  for(int r=0;r<R;r++){ ap_word acc=0; for(int c=0;c<C;c+=4) acc+=ap_dot_vi16(ap_ld_be64(&M[r*C+c]), ap_ld_be64(&V[c])); Y3[r]=acc; }
  return 0; }
