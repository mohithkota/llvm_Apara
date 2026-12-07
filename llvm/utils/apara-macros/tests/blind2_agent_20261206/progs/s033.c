#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x3bb427c1a1da059dULL,0xd73c43fad1272a25ULL,0x7a9d969146fc8893ULL,0xe158fb57a6e04b64ULL,0x885d6f33e40c2fc4ULL,0x87011b4ee8a8fc75ULL,0xfaaedb9e2fbf4968ULL,0xe7bb3348a6d7967bULL,0xf189aa6f9dfb65dcULL,0x522cbe7b80de6b34ULL,0xafe0f19af758bfe8ULL,0x7b20872a873c7488ULL,0x483e8ef571fc2c39ULL,0xac445da3f18d394cULL,0x121e2576a2b7fb29ULL,0x69ecc7624d21a23bULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=32;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 504, ixb = 16; ap_word s0=1,s1=5;
    for(int j=0;j<28;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-2); ap_word y=ap_ld_i8(B+((j*1)&63));
      s0=ap_and_i8(x,s0);
      y=ap_vreduce_min_vu4(x);
      s1=ap_nor_i16(s0,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 511, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<59;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-2); ap_word y=ap_ld_u16(B+((j*2)&63));
      s0=ap_and_i32(s1,s0);
      s1=ap_cmov_lt_u32(s1,s1,s1);
      x=ap_vadd_vu8(s0,s1);
      y=ap_vadd_vu16(s0,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 510, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<51;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,-1); ap_word y=ap_ld_i32(B+((j*4)&63));
      s0=ap_vsub_vu16(s1,s1);
      x=ap_shr_u4(s1,(s1)&7);
      x=ap_addi_i16(s0,41);
      s0=ap_nor_u8(s0,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 510, ixb = 0; ap_word s0=1,s1=3;
    for(int j=0;j<47;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,-2); ap_word y=ap_ld_u16(B+((j*2)&63));
      x=ap_and_i32(s0,x);
      x=ap_nor_u32(x,x);
      s1=ap_cmov_eq_i8(x,y,s1);
      x=ap_addi_i4(y,25);
      s0=ap_addi_u4(y,-39);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
