#include <apara_c.h>
#define N 56
static volatile const unsigned char T[16]={250,1,2,3,128,127,255,0,10,20,30,40,200,100,50,25};
unsigned char A[N] __attribute__((aligned(8))); unsigned char B[N] __attribute__((aligned(8))); unsigned char O[N] __attribute__((aligned(8)));
unsigned char O2[N] __attribute__((aligned(8)));
long long s1,s2; int n=N;
int main(void){
  for(int i=0;i<N;i++){ A[i]=T[i&15]; B[i]=T[(i*5+3)&15]; }
  for(int i=0;i<n;i+=8){ ap_word a=ap_ld_be64(A+i), b=ap_ld_be64(B+i);
    ap_word r=ap_vadd_vu8(ap_vmul_vu8(a,b), ap_vsub_vu8(b,a));
    ap_st_u64(O+i, r); }
  for(int i=0;i<N;i++) O2[i]=(unsigned char)(A[i]*B[i]+(unsigned char)(B[i]-A[i]));
  unsigned long long x=0,y=0; for(int i=0;i<N;i++){ x=x*3+O[i]; y=y*3+O2[i]; } s1=(long long)x; s2=(long long)y;
  return 0; }
