#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x62a9701b42795307ULL,0x31ef791006a3f5beULL,0x654615c938755ceeULL,0x900bd913ba9468ffULL,0xa553dacf015d02dbULL,0x41331af7cc864476ULL,0x5b28e016ad3cd5b7ULL,0x2da4f065b5dc45d5ULL,0xd08f85f7f57a3d73ULL,0x4b43e40306f0947bULL,0xe1fd69a1acbf5709ULL,0x12def708d8f0fec1ULL,0x234b3d85dc14644ULL,0x6c8186681ba3500eULL,0x6c13ceae590b969bULL,0xc0954361ca408466ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=64;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u8(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s0=ap_cmov_lt_u8(s1,s1,s0);
      s1=ap_cmov_eq_i16(s1,y,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u8(A,&ixa,1); ap_word y=ap_ld_i64(B+((j*8)&63));
      s1=ap_mul_u32(s1,x);
      y=ap_cmov_le_i32(x,s1,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 504, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<7;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-2); ap_word y=ap_ld_i32(B+((j*4)&63));
      if((y&1)==0) y=ap_add_i64(y,y); else y=ap_xor_i64(y,y);
      s0=ap_or_i16(y,s0);
      y=ap_add_i8(y,x);
      s1=ap_cmov_le_u16(x,x,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
