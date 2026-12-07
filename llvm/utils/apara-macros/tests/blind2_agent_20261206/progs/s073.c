#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0x808c46a61f492fbaULL,0x906bfdc17aeff54eULL,0x760198b72ee2002fULL,0x96345e044c3396cfULL,0x7cbb5a6d12d9b29dULL,0x84950c16677de7c6ULL,0x33c57cdf80212c26ULL,0x1c42d0fe736d4796ULL,0x414e647505a866cdULL,0xc7a20213695e57a1ULL,0x6813a3cdaaf12a5ULL,0x5a28ede26a6566f3ULL,0x6c1fb2918ec41183ULL,0x8d95605b7f8b4370ULL,0x6efba0f4fdb48b3fULL,0xdafc13092e2aa17dULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=96;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 760, ixb = 8; ap_word s0=1,s1=0;
    for(int j=0;j<27;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-1); ap_word y=ap_ld_i16(B+((j*2)&63));
      if((s0&1)==0) x=ap_add_i64(x,s0); else x=ap_xor_i64(x,s0);
      s1=ap_shl_i8(y,(y)&7);
      y=ap_addi_u32(x,-32);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<17;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,2); ap_word y=ap_ld_i64(B+((j*8)&63));
      s1=ap_addi_i16(x,-7);
      y=ap_vreduce_add_vu4(x);
      if((s1&1)==0) s1=ap_add_i64(s1,s0); else s1=ap_xor_i64(s1,s0);
      x=ap_or_u32(x,x);
      s0=ap_vadd_vi16(x,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=9;
    for(int j=0;j<(ntrip < 95 ? ntrip : 95);j++){
      ap_word x=ap_ldpi_u8(A,&ixa,1); ap_word y=ap_ld_i64(B+((j*8)&63));
      y=ap_nor_i16(y,y);
      s1=ap_addi_i64(x,22);
      s1=ap_vsub_vi16(y,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
