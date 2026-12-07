#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x333824fe61790134ULL,0x2dc5fd3d9974d75bULL,0x3f9931ee3af27f80ULL,0xc28753f8221c4e00ULL,0x404b6eaf162a01deULL,0x6210b784baa1c6f1ULL,0xaf2ed9dd87e355b2ULL,0x89e3995ab35331ceULL,0xf039772216ff82e3ULL,0x7d411fab9fb932d4ULL,0x6bf08d62331057caULL,0x9cfbba43b8e3c71fULL,0x377925b396a1da2cULL,0xe6e96d45cae8c077ULL,0x5fbd238ec9cf158dULL,0x635b4c41d283eb3aULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<48;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_u64(B+((j*8)&63));
      s1=ap_vadd_vi32(s0,x);
      y=ap_shr_i4(x,(s1)&7);
      s1=ap_vmul_vi16(y,y);
      x=ap_shl_i16(y,(x)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 796, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<85;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-1); ap_word y=ap_ld_i16(B+((j*2)&63));
      x=ap_and_u16(s1,y);
      s0=ap_nand_i4(s1,y);
      x=ap_sub_i8(y,s1);
      s1=ap_mul_i32(y,y);
      if((s0&1)==0) y=ap_add_i64(y,s1); else y=ap_xor_i64(y,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
