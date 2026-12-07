#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0xa8501e2c44dcda6aULL,0xaa99e07987751d4cULL,0x248174e5598b88dbULL,0x2c7bff261b339ffULL,0x5fefe911ff22a27bULL,0x462804db7b87a9e2ULL,0xcf72f858a4b66f8cULL,0xb0caae1c75d0dd66ULL,0x99f916b1dd45af1cULL,0x8ee58b063a46e6b0ULL,0xa94c56b9006d2cc7ULL,0x253290419fcdb9e1ULL,0x70a76e49fa60dbd6ULL,0x298a59f85e1ea978ULL,0xe7edd86756f547abULL,0xf0f1c6935d30d74ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 798, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<56;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,-1); ap_word y=ap_ld_u16(B+((j*2)&63));
      x=ap_nor_i16(s1,s1);
      y=ap_dot_acc_vi8(y,y,x);
      s1=ap_vmul_vu8(s1,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=1;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_i16(A,&ixa,2); ap_word y=ap_ld_i64(B+((j*8)&63));
      y=ap_add_u8(s0,s0);
      x=ap_addi_i32(s1,36);
      x=ap_vmul_vi16(s1,y);
      s1=ap_or_u16(s0,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
