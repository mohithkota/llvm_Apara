#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0xe0bbf37a94594d8bULL,0x827174a8623121dULL,0x484d14663ecb55e9ULL,0xf637f221aa2078e5ULL,0xaa10cae2a318d8b3ULL,0x20dd02f434d24c28ULL,0x59300965c313063dULL,0xe137404546f14170ULL,0x70d5caf6be44db9bULL,0x7546dbbd1a1c009ULL,0xe56c297e8709fec0ULL,0x213f6d69bc944c3fULL,0xa42a03970f2eded7ULL,0x9e9cc91433b52c97ULL,0x75ee364fb505d6e1ULL,0xf644a8fdd992f7f5ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=100;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<14;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,2); ap_word y=ap_ld_i16(B+((j*2)&63));
      y=ap_addi_i16(s0,-11);
      s1=ap_mul_u64(s0,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<43;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      s1=ap_sub_u16(y,s1);
      s0=ap_shl_i8(s0,(s1)&7);
      y=ap_shr_i8(y,(s1)&7);
      x=ap_addi_u8(s1,11);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
