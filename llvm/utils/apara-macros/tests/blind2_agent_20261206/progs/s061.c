#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x8e8359612e843b2cULL,0xcf4b4d1f377e6ff8ULL,0x5213dcb1e8337be0ULL,0x522aeca54b17653eULL,0xb17361dacdd173e9ULL,0x7c7573a50718c1a4ULL,0x5bfe06885b804cd5ULL,0x67ced9d210abffe1ULL,0x546dbe3076191b38ULL,0x2ae710d8f960cdcdULL,0xa1bd757455abe200ULL,0xe4ceb979019e310fULL,0xb056165880bc064aULL,0xa280ebee177f4950ULL,0x5669810a2c9defd8ULL,0x6efb16bd06c0c3e2ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=97;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=5;
    for(int j=0;j<48;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,2); ap_word y=ap_ld_u8(B+((j*1)&63));
      s1=ap_addi_i32(s0,-34);
      x=ap_xnor_u8(s0,s1);
      s1=ap_mul_i8(s0,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<(ntrip < 99 ? ntrip : 99);j++){
      ap_word x=ap_ldpi_i16(A,&ixa,1); ap_word y=ap_ld_u32(B+((j*4)&63));
      y=ap_vadd_vu8(s1,y);
      s1=ap_vadd_vi32(s0,s1);
      s1=ap_vreduce_max_vi8(s0);
      if((y&1)==0) x=ap_add_i64(x,y); else x=ap_xor_i64(x,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
