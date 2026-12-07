#include <apara_c.h>
#define N 40
long long M1[N] __attribute__((aligned(32))); long long M2[N] __attribute__((aligned(32))); long long M3[N] __attribute__((aligned(32)));
long long M4[N] __attribute__((aligned(32))); long long cs[4]; int n=8, d=2;
int main(void){
  for(int i=0;i<N;i++){ M1[i]=i*0x1111LL+1; M2[i]=M1[i]; M3[i]=M1[i]; M4[i]=M1[i]; }
  for(int i=0;i<n;i++) ap_st_u128(&M1[2*i+d], ap_ld_u128(&M1[2*i]));        /* forward overlap by d words */
  for(int i=n-1;i>=0;i--) ap_st_u128(&M2[2*i], ap_ld_u128(&M2[2*i+d]));      /* backward */
  for(int i=0;i<n;i++) ap_st_u64(&M3[i+1], ap_ld_u64(&M3[i]));              /* smear */
  for(int i=0;i<n/2;i++) ap_st_u256(&M4[4*i+4], ap_ld_u256(&M4[4*i]));      /* shifted by one block */
  unsigned long long a=0,b=0,c=0,e=0; for(int i=0;i<N;i++){ a=a*7+M1[i]; b=b*7+M2[i]; c=c*7+M3[i]; e=e*7+M4[i]; }
  cs[0]=a; cs[1]=b; cs[2]=c; cs[3]=e; return 0; }
