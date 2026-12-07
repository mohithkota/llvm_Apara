#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0x98281a61c83edd41ULL,0xfd4c656dbd0558b4ULL,0x580f58762faf2ceaULL,0x8b41e63bb2ec7273ULL,0x5fd4c6549eaa87fdULL,0xbd56968c4e93127aULL,0xaf7a8e6bb7bf3ce8ULL,0x9946349ffc55f8e3ULL,0xf9e0781b21062392ULL,0xb3f2468afd77804cULL,0x57c3aee9b1ffc1adULL,0x614454173b8650d1ULL,0xa23619ff24b42dc5ULL,0xb127f40506ecd200ULL,0x38d4bf67cebe865fULL,0xcf1c40b8748b9badULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=48;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=5;
    for(int j=0;j<6;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s0=ap_nand_i16(s1,y);
      y=ap_nand_i32(s1,s0);
      x=ap_nor_i8(s0,s1);
      if((y&1)==0) x=ap_add_i64(x,s0); else x=ap_xor_i64(x,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 376, ixb = 24; ap_word s0=1,s1=3;
    for(int j=0;j<20;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-2); ap_word y=ap_ld_i8(B+((j*1)&63));
      s0=ap_addi_u16(s1,-8);
      s0=ap_shr_u4(x,(x)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<31;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      y=ap_shl_i8(x,(s0)&7);
      s0=ap_and_i4(s1,y);
      s1=ap_dot_acc_vi8(s1,s1,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
