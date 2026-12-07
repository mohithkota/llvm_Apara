#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0x993955be58886f39ULL,0x9b11bf0cd848292dULL,0x1634106f49e1859fULL,0xed60f36482a5f8b3ULL,0x64961c0158043666ULL,0x4c663426a5dcf77ULL,0x847b35ff94ecf68ULL,0xd8f089c71a8e39a0ULL,0xa6f6626b71d81316ULL,0xcd9645cc398cfd10ULL,0x15e4afde597d31c4ULL,0x7f75b7e0ffad6e8bULL,0xeade4845544cefd3ULL,0x8ad217729b975338ULL,0xd609577e6b6c02ceULL,0x33080f0ebaff0221ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 376, ixb = 16; ap_word s0=1,s1=4;
    for(int j=0;j<21;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-1); ap_word y=ap_ld_u32(B+((j*4)&63));
      s0=ap_addi_i64(s1,25);
      x=ap_vreduce_min_vu8(s1);
      if((s0&1)==0) s0=ap_add_i64(s0,y); else s0=ap_xor_i64(s0,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 380, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<45;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-1); ap_word y=ap_ld_i32(B+((j*4)&63));
      x=ap_add_u8(y,s0);
      y=ap_shr_i4(y,(s1)&7);
      s0=ap_shl_i4(x,(x)&7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
