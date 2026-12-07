#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x49a6b7ec49f1b610ULL,0xd83f117e83a52df2ULL,0x719afa40384e79cfULL,0x875a9fb5755d2835ULL,0x8d1f5291716ed94cULL,0x56c259feed4392a7ULL,0xa3b5fc07d36d7889ULL,0xe668dec36fbc5701ULL,0x126df3f639bd3477ULL,0x8f98274be2aa8420ULL,0x439841a97796606eULL,0xa7da21a232638fc0ULL,0x9f95da6f792c8716ULL,0xbb59287b1f1f7cdULL,0x1ce72dc741c090f3ULL,0x8741ebde28c00218ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=6;
    for(int j=0;j<(ntrip < 99 ? ntrip : 99);j++){
      ap_word x=ap_ldpi_i16(A,&ixa,2); ap_word y=ap_ld_i32(B+((j*4)&63));
      s0=ap_vsub_vi32(y,x);
      y=ap_vreduce_min_vu16(s0);
      y=ap_xnor_u8(x,y);
      y=ap_vadd_vi32(s1,s0);
      x=ap_dot_acc_vu4(x,y,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 799, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<25;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,-1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s0=ap_vreduce_min_vi8(s1);
      y=ap_shr_u16(s1,(y)&7);
      s0=ap_cmov_gt_u16(s1,s0,s0);
      y=ap_shr_u32(x,(x)&7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
