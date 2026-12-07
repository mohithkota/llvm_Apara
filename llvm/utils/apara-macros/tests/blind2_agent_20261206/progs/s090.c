#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x17bac194b6ae4b1dULL,0xa8d3ae7c7b24b13fULL,0x960c93f393194fb9ULL,0xa268a4454f4f0eafULL,0x5ad73fc6e2ed2a3cULL,0x738617b6ce12e6b1ULL,0xe36c2c0b93891386ULL,0xd16324f6f838c643ULL,0x43c52a434e80ca34ULL,0x45d831da7d05d478ULL,0x1304015f5ea85974ULL,0xbb46be3f8bfd99f1ULL,0xa81d51624d7cdf4ULL,0xadd6bea1fa5f98bcULL,0xf3b2485da28b111fULL,0xd8c660f6fd3e7a73ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<38;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      x=ap_shr_i8(y,(x)&7);
      y=ap_add_u32(x,y);
      s0=ap_vmul_vi32(x,s1);
      s0=ap_dot_acc_vu32(s0,y,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 508, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<61;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-2); ap_word y=ap_ld_u64(B+((j*8)&63));
      y=ap_vsub_vi8(y,s0);
      x=ap_dot_acc_vi16(x,s1,y);
      s0=ap_vreduce_min_vi32(y);
      s0=ap_cmov_ge_i8(s0,s0,s0);
      x=ap_vsub_vi8(s0,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<(ntrip < 63 ? ntrip : 63);j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_i32(B+((j*4)&63));
      s0=ap_cmov_le_u8(x,x,s0);
      y=ap_xnor_i8(y,x);
      s1=ap_nor_i32(s1,y);
      s1=ap_add_u16(y,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
