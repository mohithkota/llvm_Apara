#include <apara_c.h>
#define N 96
static volatile const unsigned char TB[16]={0x12,0xf0,0x33,0x7e,0x80,0x01,0xff,0x55,0xaa,0x0f,0x10,0x99,0x3c,0xc3,0x42,0x24};
unsigned char D[N]; int H1[16]; int H2[16]; long long cs1,cs2; int n=N;
int main(void){
  for(int i=0;i<N;i++) D[i]=(unsigned char)(TB[i&15]+ (i>>4)*7);
  for(int i=0;i<n;i++){ ap_word b=ap_ld_u8(&D[i]); ap_word hi=ap_slice(b,7,4), lo=ap_slice(b,3,0);
    H1[hi]++; H1[lo]++; }
  for(int i=0;i<n;i++){ H2[D[i]>>4]++; H2[D[i]&15]++; }
  long long c=0; for(int i=0;i<16;i++) c=ap_add_i64(c, ap_mul_i64(H1[i], i+1)); cs1=c;
  long long d=0; for(int i=0;i<16;i++) d+= (long long)H2[i]*(i+1); cs2=d;
  return 0; }
