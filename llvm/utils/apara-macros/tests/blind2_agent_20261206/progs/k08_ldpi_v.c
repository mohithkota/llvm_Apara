#include <apara_c.h>
#define N 32
static volatile const short T16[N]={1,-2,3,-4,5,-6,7,-8,9,-10,11,-12,13,-14,15,-16,17,-18,19,-20,21,-22,23,-24,25,-26,27,-28,29,-30,31,-32};
static volatile const int T32[N]={100,-200,300,-400,500,-600,700,-800,900,-1000,1100,-1200,1300,-1400,1500,-1600,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
short A16[N] __attribute__((aligned(8))); int A32[N] __attribute__((aligned(8)));
unsigned char A8[N] __attribute__((aligned(8)));
long long fw16, bw16, fw32, bw32, fw8, bw8, ixa, ixb, ixc, ixd, sref16, sref32;
int cnt=N;
int main(void){
  for(int i=0;i<N;i++){A16[i]=T16[i];A32[i]=T32[i];A8[i]=(unsigned char)(T16[i]*5+3);}
  long long ix=0; ap_word s=0;
  for(int i=0;i<cnt;i++) s=ap_add_i64(s, ap_ldpi_i16(A16,&ix,1));
  fw16=s; ixa=ix;
  ix=2*(N-1); s=0;
  for(int i=0;i<cnt;i++) s=ap_add_i64(s, ap_mul_i64(ap_ldpi_i16(A16,&ix,-1), i+1));
  bw16=s; ixb=ix;
  ix=0; s=0; for(int i=0;i<cnt;i++) s+=ap_ldpi_i32(A32,&ix,1); fw32=s; ixc=ix;
  ix=4*(N-1); s=0; for(int i=0;i<cnt;i++) s=ap_xor_i64(s,ap_ldpi_i32(A32,&ix,-1)+i); bw32=s; ixd=ix;
  ix=0; s=0; for(int i=0;i<cnt;i++) s+=ap_ldpi_u8(A8,&ix,1); fw8=s;
  ix=N-1; s=0; for(int i=0;i<cnt;i++) s=s*3+ap_ldpi_u8(A8,&ix,-1); bw8=s;
  long long r=0; for(int i=0;i<N;i++) r+=A16[i]*(long long)(i+1); sref16=r;
  r=0; for(int i=N-1;i>=0;i--) r^= (long long)A32[i]+(N-1-i); sref32=r;
  return 0; }
