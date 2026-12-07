#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x4b4961f171b90163ULL,0xe8d054b6ee34cf80ULL,0x7bfb802440c01e4bULL,0x1648a4f8a8e9f01dULL,0xbffd3ed362ff4e45ULL,0x134feb88141aaaa2ULL,0x33d76830a8cf5843ULL,0x12ecac414a700e30ULL,0xa0d2376ad396696bULL,0xd7b043974e940e2aULL,0x9c773c39bf0a6242ULL,0x38f3f0310f606817ULL,0xd852923ca96169b6ULL,0xdf1b92cff118b2b2ULL,0x5401a3a820c2bd34ULL,0x4615045f3c1d8bb9ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 799, ixb = 24; ap_word s0=1,s1=6;
    for(int j=0;j<96;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-2); ap_word y=ap_ld_i8(B+((j*1)&63));
      x=ap_vadd_vi32(y,x);
      y=ap_cmov_le_i4(x,x,y);
      x=ap_shr_i4(s1,(s1)&7);
      x=ap_vsub_vu32(s0,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 798, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<33;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,-2); ap_word y=ap_ld_i64(B+((j*8)&63));
      y=ap_vreduce_max_vu8(x);
      s1=ap_cmov_eq_u8(y,s0,s1);
      y=ap_or_i4(s0,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 799, ixb = 0; ap_word s0=1,s1=4;
    for(int j=0;j<85;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-1); ap_word y=ap_ld_i16(B+((j*2)&63));
      y=ap_xor_u64(s1,x);
      x=ap_vreduce_add_vu32(s1);
      s1=ap_vsub_vi16(y,y);
      s1=ap_vsub_vi16(s0,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 799, ixb = 0; ap_word s0=1,s1=5;
    for(int j=0;j<12;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s1=ap_vadd_vi16(s1,s1);
      y=ap_vadd_vi32(s1,s0);
      y=ap_vsub_vi8(x,x);
      s1=ap_add_u32(s1,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
