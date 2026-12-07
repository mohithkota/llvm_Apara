#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0xb3fb08f34b48c38bULL,0x73374ae0759d7578ULL,0x52797fda22e86787ULL,0x1b5f16affebc4cbcULL,0xd1df91552796bfbcULL,0xacdf3af3ac874d62ULL,0x376e2620991833ebULL,0xab4e9ae5b6f1947fULL,0xce50a54b69183a18ULL,0x3c10c3fb614d885bULL,0xa626e378665f9ddcULL,0x813539421292bdf1ULL,0xc59a640951dc1c82ULL,0x60590589469d0041ULL,0xe3abea7dc7e3fbf3ULL,0xdb5c916e7222c1d9ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=48;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_i8(A,&ixa,2); ap_word y=ap_ld_u64(B+((j*8)&63));
      s0=ap_addi_u32(x,-21);
      s1=ap_dot_acc_vi4(s1,x,x);
      s0=ap_vreduce_add_vi32(s0);
      s1=ap_addi_i8(x,-31);
      y=ap_vmul_vi8(s1,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<10;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      x=ap_nor_i16(x,s0);
      x=ap_and_u8(s1,s0);
      s0=ap_add_u32(y,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
