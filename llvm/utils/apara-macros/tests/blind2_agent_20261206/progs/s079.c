#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x597991d17000368dULL,0x29b629a9988a0c48ULL,0x3ef2db723dac4e90ULL,0xb13fdde3b945990fULL,0x27af6f597e957f3fULL,0x59d5d2d410efc1e4ULL,0x3356e050079cc01aULL,0xf972e65f1c222b66ULL,0x7db72440b9cb7073ULL,0x4f1e440fb7a82a31ULL,0x68f455a22c36c0e2ULL,0xd3fb7d687b311877ULL,0x5e29b40eb03d30c4ULL,0xd1540dce9e57da2dULL,0x61d30068178b6965ULL,0x427ca6361b387d4bULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=2;
    for(int j=0;j<34;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,1); ap_word y=ap_ld_u64(B+((j*8)&63));
      s1=ap_or_i16(y,s0);
      y=ap_xor_i32(s0,x);
      if((s0&1)==0) x=ap_add_i64(x,s0); else x=ap_xor_i64(x,s0);
      s0=ap_dot_acc_vi4(s0,y,x);
      x=ap_shl_i32(s1,(x)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=2;
    for(int j=0;j<(ntrip < 63 ? ntrip : 63);j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_u64(B+((j*8)&63));
      y=ap_nand_u64(x,s0);
      y=ap_shl_i16(y,(s1)&7);
      y=ap_and_i64(s0,s1);
      x=ap_or_u16(y,x);
      s1=ap_or_u4(x,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
