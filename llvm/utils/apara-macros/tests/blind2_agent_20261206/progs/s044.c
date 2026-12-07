#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x8abead7885201011ULL,0xdcae6e9fb39cfd4bULL,0x2d39f5ab1ddd2106ULL,0x39a40dfe612b6cd5ULL,0x772eaea4a212290ULL,0x1ddccf2d39850d17ULL,0x24115e491959d9dULL,0x281cdb9319a56746ULL,0x8382b56ec64235ebULL,0xfd4f6854b0567812ULL,0xb189e3704d90437bULL,0x60e09044a24eb80dULL,0x67b13551974b9753ULL,0xb0f9aafcc41edca6ULL,0x537c9792ab8755c5ULL,0x12d465da5bb88633ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=50;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 796, ixb = 0; ap_word s0=1,s1=5;
    for(int j=0;j<13;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-2); ap_word y=ap_ld_i16(B+((j*2)&63));
      s0=ap_shr_i8(s0,(x)&7);
      y=ap_vsub_vu32(y,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 799, ixb = 16; ap_word s0=1,s1=5;
    for(int j=0;j<95;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-1); ap_word y=ap_ld_i8(B+((j*1)&63));
      s1=ap_cmov_ge_u4(y,y,s1);
      y=ap_cmov_eq_i32(x,s0,y);
      if((s0&1)==0) y=ap_add_i64(y,s0); else y=ap_xor_i64(y,s0);
      x=ap_vadd_vu16(s0,s0);
      s1=ap_vreduce_add_vi16(s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<(ntrip < 99 ? ntrip : 99);j++){
      ap_word x=ap_ldpi_i8(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      if((x&1)==0) s1=ap_add_i64(s1,s0); else s1=ap_xor_i64(s1,s0);
      s0=ap_shr_i8(s0,(x)&7);
      s1=ap_or_u32(s0,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
