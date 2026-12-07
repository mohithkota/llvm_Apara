#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0x9b576d64c4905c09ULL,0xff6b17a4b406dd29ULL,0x23fd7e3642408ea4ULL,0xda2f6b1d5822d7b0ULL,0x264a6630108ed79cULL,0x6a806097d8d8d5edULL,0xe55a1fb1559d3b5bULL,0x4cb8dc4835d321c0ULL,0xae6c028ab1963757ULL,0x1399ac115596030cULL,0xdc45b19892059577ULL,0x77ba26042ba9689fULL,0xf0ada69e8ac0a4ULL,0x2530a93c39229c35ULL,0x761caf2595894f46ULL,0xc91f4452da6c3109ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=48;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=2;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_u16(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      x=ap_mul_u4(y,y);
      s0=ap_xnor_i16(s0,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=8;
    for(int j=0;j<38;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,2); ap_word y=ap_ld_u64(B+((j*8)&63));
      s0=ap_cmov_gt_u32(s0,s1,s0);
      x=ap_nand_i16(y,s0);
      x=ap_shr_i32(s0,(s0)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<24;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_i8(B+((j*1)&63));
      s0=ap_vadd_vu32(s0,s1);
      x=ap_vreduce_min_vi8(x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_i8(B+((j*1)&63));
      x=ap_add_i4(y,y);
      s0=ap_nor_u16(s1,s1);
      s1=ap_vadd_vu32(y,s0);
      s1=ap_nand_u32(x,s1);
      y=ap_or_i16(y,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
