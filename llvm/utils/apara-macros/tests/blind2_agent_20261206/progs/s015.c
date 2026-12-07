#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x8575062102fbcd4fULL,0x942dc06bc69f265ULL,0xe9bb466a28738582ULL,0x3d2bd371fc80be13ULL,0xe11160004524a7cULL,0xce0c3f08e12656f1ULL,0x25b2116aae6cff55ULL,0xb1dcec40db7aca58ULL,0x5e06e22dfff3f4ecULL,0x1dfc388c3d5df972ULL,0x77616364568c4396ULL,0x5b11bb37b54c3950ULL,0x646c2d6447d43398ULL,0x5826a9974368903dULL,0xef5e7d7a3a862aacULL,0x34d474c0db9b3642ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=32;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 504, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<18;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-2); ap_word y=ap_ld_u8(B+((j*1)&63));
      s0=ap_nand_u8(s0,s1);
      x=ap_vreduce_add_vi16(x);
      s1=ap_dot_acc_vi16(s1,x,s0);
      if((x&1)==0) s1=ap_add_i64(s1,x); else s1=ap_xor_i64(s1,x);
      s1=ap_xnor_i32(s1,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=7;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u16(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      if((x&1)==0) s1=ap_add_i64(s1,s0); else s1=ap_xor_i64(s1,s0);
      s1=ap_add_i64(s1,s1);
      x=ap_shl_u16(x,(s0)&7);
      if((s0&1)==0) s1=ap_add_i64(s1,y); else s1=ap_xor_i64(s1,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 504, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<6;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-2); ap_word y=ap_ld_i8(B+((j*1)&63));
      x=ap_vreduce_min_vi4(s1);
      s0=ap_add_u64(s1,s1);
      s0=ap_shl_u8(s0,(s1)&7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
