#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0x7b00c7f4781ef86fULL,0x6abd685a48f165d5ULL,0x725ed09d3a0562d5ULL,0x68d605d4017f9ee6ULL,0xa85f68b6daa8b2a6ULL,0x424458b6b6043106ULL,0xa28f17d83ce44e27ULL,0x297c5e538f12d92ULL,0x4d52bc614bedce03ULL,0x55c6b62bd09e0492ULL,0x2456de76aaadd6b8ULL,0xbe506564f3a16071ULL,0x4f6341279a23bef7ULL,0xca0bc36c05adb3fcULL,0xf4c9da653868e6d9ULL,0x40e5c51e9a508bb1ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=96;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 767, ixb = 0; ap_word s0=1,s1=3;
    for(int j=0;j<43;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-1); ap_word y=ap_ld_u64(B+((j*8)&63));
      s0=ap_vsub_vu8(s1,x);
      x=ap_dot_acc_vu4(x,y,s0);
      y=ap_shr_i16(x,(s0)&7);
      s1=ap_sub_i16(s0,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 767, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<5;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-1); ap_word y=ap_ld_u64(B+((j*8)&63));
      x=ap_addi_i16(x,40);
      x=ap_xnor_i4(s1,s0);
      s1=ap_cmov_le_i8(s1,s0,s1);
      x=ap_and_i4(x,x);
      x=ap_vsub_vi16(x,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
