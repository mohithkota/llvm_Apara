#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x90d85d37eb85403cULL,0x5a7188d0b91396c7ULL,0x1d15f88ee21516caULL,0x5afa301f1780c658ULL,0x2c3f6b5a25d795f5ULL,0x1f344c9f6434192dULL,0x293c3067c9b06b56ULL,0x870b9b194e7c4a4ULL,0x8dac33419eba8fd8ULL,0x1e7c4eb1e6659a69ULL,0x9f284655adc3debaULL,0x5e2c1ad4d5eaf2faULL,0xe8225a1f6602443bULL,0xa7d9b4501fc8ee9bULL,0xc55201111211d29fULL,0xa60dc01eefa04ee1ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=97;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 792, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<23;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-2); ap_word y=ap_ld_i32(B+((j*4)&63));
      x=ap_sub_i64(y,x);
      s1=ap_addi_i16(y,-9);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 798, ixb = 0; ap_word s0=1,s1=4;
    for(int j=0;j<26;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,-1); ap_word y=ap_ld_u64(B+((j*8)&63));
      x=ap_cmov_ge_u32(x,s0,x);
      x=ap_xnor_u8(s1,x);
      y=ap_shr_i32(y,(s0)&7);
      x=ap_xor_i32(x,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
