#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0xfbb3e84e0ef15212ULL,0xf5913f13055665f0ULL,0xeb174f64cd268110ULL,0xca37417ae8cd8ad5ULL,0xe0045dce48d39be1ULL,0x1a6566141ec2c0ULL,0xa0825acb80a50dd9ULL,0x3f6582262d2c309bULL,0xbafe686044f85bd6ULL,0x6eb1135ca700bc19ULL,0x8f61f0375d50c5f7ULL,0x8af34e8144a15d89ULL,0x937f5a1913e75c17ULL,0xd3cca1416868d91dULL,0xfb46a8447d71435fULL,0x5875d21463d45566ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=7;
    for(int j=0;j<49;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_i32(B+((j*4)&63));
      s1=ap_vreduce_max_vi16(y);
      s0=ap_vreduce_add_vu32(y);
      y=ap_shr_u32(s0,(x)&7);
      s0=ap_and_u64(x,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_i16(A,&ixa,2); ap_word y=ap_ld_i64(B+((j*8)&63));
      x=ap_vmul_vu8(s0,x);
      y=ap_mul_u32(s0,y);
      s0=ap_cmov_lt_i4(s1,s0,s0);
      x=ap_dot_acc_vu32(x,x,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
