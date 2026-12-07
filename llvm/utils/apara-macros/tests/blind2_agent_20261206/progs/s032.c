#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0x36af971eed2ef1c1ULL,0x4d99d19c2507759bULL,0xe6746772b2c75357ULL,0x7f0a674d3ce0216cULL,0xb861afb70639f08bULL,0x19a9067509de6e53ULL,0x82490b3b5320dff0ULL,0xd7d3a0ae54913be5ULL,0x85d62cf30e9ba56dULL,0xf1d7e893b0c9049eULL,0xe1bda755fe1f014eULL,0x5ef7475278015f97ULL,0x30e56599e90c3bULL,0xc15930b68adb5a90ULL,0x205c5a84c812ab06ULL,0x268bfa986502637ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_i64(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s1=ap_vreduce_add_vi4(s1);
      s1=ap_dot_acc_vu4(s1,y,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 376, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<14;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-2); ap_word y=ap_ld_i32(B+((j*4)&63));
      y=ap_nor_i64(s0,x);
      x=ap_vadd_vu8(x,s1);
      y=ap_or_i4(x,x);
      x=ap_dot_acc_vi32(x,y,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 376, ixb = 24; ap_word s0=1,s1=7;
    for(int j=0;j<21;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-2); ap_word y=ap_ld_i8(B+((j*1)&63));
      s1=ap_cmov_ge_u4(y,y,s1);
      s0=ap_mul_u64(y,s0);
      x=ap_sub_i4(x,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 380, ixb = 0; ap_word s0=1,s1=5;
    for(int j=0;j<19;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-1); ap_word y=ap_ld_u16(B+((j*2)&63));
      x=ap_xnor_i32(s0,s0);
      s0=ap_nor_i8(s0,s1);
      x=ap_addi_i4(x,26);
      y=ap_vreduce_add_vu16(s0);
      s1=ap_add_u16(y,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
