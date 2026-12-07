#include <apara_c.h>
#define N 32
static volatile const long long T[N]={1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32};
long long SRC[N] __attribute__((aligned(32))); long long DST[N] __attribute__((aligned(32))); long long DST2[N] __attribute__((aligned(32)));
long long cs, cs2; int k=3, m=5;
int main(void){
  for(int i=0;i<N;i++) {SRC[i]=T[i]*1000003LL+i; DST[i]=0; DST2[i]=-1;}
  for(int i=0;i<k;i++){ ap_st_u128(&DST[2*i+2], ap_ld_u128(&SRC[2*(k-i)])); }
  for(int i=0;i<m;i++){ ap_st_u256(&DST2[4*i], ap_ld_u256(&SRC[4*((i*3)%8)])); }
  unsigned long long s=0,s2=0; for(int i=0;i<N;i++){ s=s*31+(unsigned long long)DST[i]; s2=s2*17^(unsigned long long)DST2[i]; } cs=(long long)s; cs2=(long long)s2;
  return 0; }
