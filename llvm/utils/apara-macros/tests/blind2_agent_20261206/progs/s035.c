#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0x21b8c26bc02373abULL,0x5728e6bebf4f7e60ULL,0x276fbc83dd7398f1ULL,0x6e858f374931300eULL,0x408ccec5f72fc1ddULL,0xfd2dcec9115dfe4ULL,0x8697ca55bf54e44eULL,0xdce05de7c1410414ULL,0xccca9f1fede003f4ULL,0xa7244dd0462c37f3ULL,0xce2f7ecc5ddaed5bULL,0xeb60fe56b7a3e3b4ULL,0xee46748c95d6007fULL,0x18c22cfcc0181bf8ULL,0x234f9b45d4226e6ULL,0x839b6d09f48a5c3dULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=96;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=5;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      s1=ap_xor_i8(y,x);
      s1=ap_nand_u4(x,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<54;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,2); ap_word y=ap_ld_i8(B+((j*1)&63));
      s1=ap_dot_acc_vu16(s1,x,x);
      if((s1&1)==0) x=ap_add_i64(x,s1); else x=ap_xor_i64(x,s1);
      y=ap_add_i8(y,y);
      y=ap_nand_u64(y,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
