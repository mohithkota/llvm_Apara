#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0xbd02344734aa53ffULL,0xfb831e4da4581ab3ULL,0x337fdf27f24cdea7ULL,0x3141cbca0a8c81dbULL,0x67c84558730bda74ULL,0xf181d8665a7b685dULL,0xce2f622449b515f5ULL,0x42a2a94de07e1ef7ULL,0x7337ee9ff77badffULL,0x9d866eb2cdcc0a92ULL,0x48af5a426b4596fdULL,0x947b585bdf30b9dbULL,0x32e93321ac7ad0aULL,0x36a6d1a67d599072ULL,0xc106e852784f5477ULL,0x73ca374712cd0706ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<(ntrip < 63 ? ntrip : 63);j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      if((s0&1)==0) y=ap_add_i64(y,y); else y=ap_xor_i64(y,y);
      y=ap_vreduce_max_vi16(x);
      s0=ap_or_i8(y,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 511, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<30;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,-2); ap_word y=ap_ld_u16(B+((j*2)&63));
      y=ap_cmov_eq_u16(s1,x,y);
      s1=ap_vreduce_max_vu32(s0);
      x=ap_xnor_i32(x,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<12;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,1); ap_word y=ap_ld_i8(B+((j*1)&63));
      x=ap_cmov_lt_i8(s0,s0,x);
      y=ap_shl_u4(y,(y)&7);
      y=ap_vmul_vu16(s1,y);
      y=ap_add_u4(x,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=9;
    for(int j=0;j<28;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,1); ap_word y=ap_ld_u64(B+((j*8)&63));
      s0=ap_vadd_vu16(s1,x);
      y=ap_addi_u64(y,-35);
      x=ap_vreduce_min_vi32(s1);
      s0=ap_xnor_u16(s1,y);
      y=ap_shr_i8(s1,(x)&7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
