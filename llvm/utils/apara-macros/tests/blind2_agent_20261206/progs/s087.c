#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x306dcb3dbce80083ULL,0xd6cfbf25e008364fULL,0x8a6145f9d02fc873ULL,0x47e6893b1a28f9fbULL,0x55deee50c10f3ee2ULL,0x8b162cd0a50b9c2eULL,0x53e8dbe1b48ba882ULL,0xb5bbfa9be17d947eULL,0x1f580b20e87f3992ULL,0x5d1a4e0fe548ff6eULL,0x46aeb2bb03e93081ULL,0xc13e415262aac2c9ULL,0xd6141e8e16eb4e19ULL,0x8393dc8b7f2a515cULL,0xe47913379dab7e96ULL,0x11d04762b379a207ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 511, ixb = 24; ap_word s0=1,s1=9;
    for(int j=0;j<10;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,-2); ap_word y=ap_ld_i32(B+((j*4)&63));
      s0=ap_and_u64(s1,y);
      s0=ap_cmov_eq_i64(s0,x,s0);
      s0=ap_shr_u64(s0,(x)&7);
      x=ap_shl_i64(x,(x)&7);
      s0=ap_shl_u32(y,(s1)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=3;
    for(int j=0;j<(ntrip < 63 ? ntrip : 63);j++){
      ap_word x=ap_ldpi_i32(A,&ixa,2); ap_word y=ap_ld_u32(B+((j*4)&63));
      s0=ap_or_u4(x,x);
      y=ap_nor_u32(s1,s0);
      y=ap_xor_i16(s0,x);
      x=ap_add_u16(x,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
