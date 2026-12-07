#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0xf33f5a5876980fbeULL,0x33363eba63bf9de9ULL,0x4c067f05e89b0901ULL,0x6b09ffbe0d82111eULL,0x3cc008a5d792c305ULL,0x4d2761244818fccaULL,0xd73c4c1bc0aac5e6ULL,0x7d5e445a702d3b66ULL,0x154b53493b24d85bULL,0xd8e02e4655abdf1aULL,0x3a386db34d4bd425ULL,0xca0a4d50552fd888ULL,0xf76e61f885e666fULL,0xa8ba76b701f3c9aaULL,0x9714403c69b81c44ULL,0x9b5c34fae64c9aedULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 760, ixb = 24; ap_word s0=1,s1=2;
    for(int j=0;j<34;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-2); ap_word y=ap_ld_u16(B+((j*2)&63));
      x=ap_xnor_i8(x,s0);
      s1=ap_mul_u64(y,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 764, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<60;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-2); ap_word y=ap_ld_u64(B+((j*8)&63));
      if((s1&1)==0) s1=ap_add_i64(s1,s0); else s1=ap_xor_i64(s1,s0);
      y=ap_shl_u64(y,(x)&7);
      s1=ap_cmov_ge_u8(y,x,s1);
      x=ap_vreduce_max_vi8(y);
      s1=ap_vreduce_min_vi8(x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<46;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,2); ap_word y=ap_ld_i8(B+((j*1)&63));
      s1=ap_vsub_vu16(s1,s1);
      s1=ap_vmul_vu16(x,s0);
      y=ap_nand_i32(s0,x);
      s0=ap_vmul_vu8(s0,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 760, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<36;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-1); ap_word y=ap_ld_u64(B+((j*8)&63));
      x=ap_vreduce_add_vi16(s1);
      s1=ap_shr_u16(s0,(y)&7);
      s1=ap_cmov_lt_i16(y,x,s1);
      y=ap_vadd_vi8(s1,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
