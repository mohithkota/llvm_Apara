#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x8e5a9cc0705e3831ULL,0x7ba75c8f4c44dd04ULL,0xf57fbd8ce3cc5d2dULL,0x6161390b7ccf00a0ULL,0x724dd9d938107c57ULL,0x93cfa601547f919eULL,0x61d11cfdbb361275ULL,0xe972970be055b9fcULL,0xe0e91a95fa70c5c8ULL,0xb946f5d83573dda5ULL,0xe567a4d3335c29bULL,0xfd608cef7ee3dfcdULL,0x8c84a316ccb5fdd1ULL,0x99021e1973eda458ULL,0x8ac826f6174a2a47ULL,0x8408768157114a3aULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=32;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<21;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,1); ap_word y=ap_ld_i32(B+((j*4)&63));
      x=ap_vadd_vu32(x,y);
      if((s1&1)==0) x=ap_add_i64(x,y); else x=ap_xor_i64(x,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 504, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<10;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-2); ap_word y=ap_ld_u32(B+((j*4)&63));
      s1=ap_cmov_ge_u8(y,s0,s1);
      s1=ap_vsub_vi32(s0,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<46;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s0=ap_shr_i64(s1,(s0)&7);
      s0=ap_vreduce_max_vu16(x);
      s0=ap_vsub_vu8(y,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
