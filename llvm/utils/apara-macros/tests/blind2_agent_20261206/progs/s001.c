#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0xd8f16adf91b7584aULL,0xc386bbc4cd613e30ULL,0x414c343c1027c4d1ULL,0x7ed4d57b1e2feb89ULL,0x7311d8a3c2ce6f44ULL,0xa6cecc1b78e51061ULL,0xc9e9c616612e7696ULL,0x18072e8c35bf992dULL,0x741c7a87ce42c82ULL,0xd5f4b3b2e4b06ce6ULL,0x6ec9d28663ca828dULL,0xc324c9859b810e76ULL,0x8a05a6c4647159ULL,0x7204e52db2221a58ULL,0xb8b6d8fe442e3d43ULL,0x3a902931cd447e35ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=3;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u16(A,&ixa,1); ap_word y=ap_ld_i8(B+((j*1)&63));
      s1=ap_vreduce_min_vi32(y);
      s0=ap_add_u8(y,s1);
      s0=ap_addi_i8(x,45);
      s0=ap_or_u64(s1,y);
      x=ap_shr_i32(s1,(s1)&7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=1;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_u32(B+((j*4)&63));
      s1=ap_cmov_lt_u16(x,y,s1);
      s0=ap_vreduce_min_vu16(s1);
      x=ap_cmov_gt_u32(y,y,x);
      s0=ap_shr_u16(y,(s1)&7);
      y=ap_shl_u8(x,(s1)&7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
