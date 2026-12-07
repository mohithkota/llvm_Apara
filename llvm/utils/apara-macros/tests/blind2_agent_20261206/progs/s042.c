#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0xbdd640fb06671ad1ULL,0x3eb13b9046685257ULL,0x23b8c1e9392456deULL,0x1a3d1fa7bc8960a9ULL,0xbd9c66b3ad3c2d6dULL,0x8b9d2434e465e150ULL,0x972a846916419f82ULL,0x822e8f36c031199ULL,0x17fc695a07a0ca6eULL,0x3b8faa1837f8a88bULL,0x9a1de644815ef6d1ULL,0x8fadc1a606cb0fb3ULL,0xb74d0fb132e70629ULL,0xb38a088ca65ed389ULL,0x6b65a6a48b8148f6ULL,0x72ff5d2a386ecbe0ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 383, ixb = 0; ap_word s0=1,s1=5;
    for(int j=0;j<26;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-1); ap_word y=ap_ld_i32(B+((j*4)&63));
      s0=ap_or_i4(x,s0);
      x=ap_vreduce_min_vu4(x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_u16(A,&ixa,1); ap_word y=ap_ld_i64(B+((j*8)&63));
      if((s1&1)==0) s1=ap_add_i64(s1,s0); else s1=ap_xor_i64(s1,s0);
      s0=ap_cmov_lt_i32(s0,y,s0);
      y=ap_cmov_gt_u16(x,y,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=4;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_i64(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      s1=ap_nor_u16(s0,y);
      s0=ap_nor_u64(y,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
