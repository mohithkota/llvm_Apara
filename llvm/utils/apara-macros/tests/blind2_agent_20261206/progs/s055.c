#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0xf35cb8a9fce5e9d7ULL,0x266480ae323d3ab0ULL,0xbd47607bffb72cb3ULL,0xd75ba9794d7cf73eULL,0xbf445e191464d57dULL,0x4d4bc8562f0b8152ULL,0x5a0406b716a88b77ULL,0xb8cbfce3ea7dccddULL,0xf7349a5fec1e080fULL,0xa9a1f92bddd4c048ULL,0x8a6387ba78d28658ULL,0x634d7dc962a59f95ULL,0x67de8f7480e5920eULL,0xb816aaf85177e907ULL,0x6dcbd07ff3cd8ce1ULL,0x88c11d41fd50b64cULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<5;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,1); ap_word y=ap_ld_i8(B+((j*1)&63));
      y=ap_and_u8(s1,y);
      x=ap_nor_i64(s0,x);
      s1=ap_mul_i16(y,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=7;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_u64(B+((j*8)&63));
      x=ap_vmul_vu32(x,s0);
      y=ap_sub_u64(s0,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
