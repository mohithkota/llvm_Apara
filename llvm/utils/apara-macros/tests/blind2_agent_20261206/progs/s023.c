#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0xd46375dce47682e6ULL,0x45f21da156393d8ULL,0x4e86c4fa978f18a7ULL,0x611244c06c7ab5c9ULL,0x5bab1eec87b3d90eULL,0xb9d8249e215b8892ULL,0x447324943126b9c3ULL,0x39a7b8871cf92e3ULL,0x9ec2d776389605feULL,0xe6d30f0a747d0a2bULL,0x1b1c3f27065720ceULL,0xfb34ccc515f54a5cULL,0x7f8cb6d1b5c318e9ULL,0x5032a7e6bd6eed6ULL,0xa0aeb4e5833bfa03ULL,0x6e6944d3bbf5204aULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=48;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 760, ixb = 16; ap_word s0=1,s1=9;
    for(int j=0;j<28;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-2); ap_word y=ap_ld_i8(B+((j*1)&63));
      x=ap_shr_i16(s0,(s0)&7);
      y=ap_vreduce_add_vu8(s1);
      x=ap_cmov_eq_u8(y,x,x);
      s0=ap_sub_u4(s0,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 767, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<18;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,-2); ap_word y=ap_ld_u64(B+((j*8)&63));
      s1=ap_mul_u16(y,x);
      s1=ap_shl_i16(x,(s1)&7);
      x=ap_addi_u32(x,6);
      s1=ap_vreduce_max_vi32(s0);
      y=ap_nand_i64(s0,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
