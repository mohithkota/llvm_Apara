#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x8090c4bdd6a74dbeULL,0x2974bcb68d62d777ULL,0xd23b9e693eff111cULL,0x3b3cff92fe5d4775ULL,0x8d6568e2d525350fULL,0xed25c282417e93afULL,0x65ba9d39de053771ULL,0xf7c630a48c5cb75bULL,0xbb41be5476afdd56ULL,0x8c514596b2290794ULL,0xa1011f7386048e6bULL,0x9608509a57a87375ULL,0x5c377356a91fdd94ULL,0xff28e85f63035808ULL,0x676597a7471718d2ULL,0xfbdd47bbb27db204ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=64;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<(ntrip < 63 ? ntrip : 63);j++){
      ap_word x=ap_ldpi_i8(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s1=ap_vadd_vu8(y,x);
      x=ap_mul_u32(x,x);
      s1=ap_shr_i32(s1,(x)&7);
      s1=ap_shl_u64(s0,(x)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<33;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_u64(B+((j*8)&63));
      x=ap_dot_acc_vu8(x,s0,s1);
      s0=ap_vadd_vu32(x,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
