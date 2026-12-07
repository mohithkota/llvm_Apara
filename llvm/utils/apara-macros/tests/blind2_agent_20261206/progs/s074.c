#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0x1ee0a0fb51bbcbc5ULL,0x4f2291bbcccc33d9ULL,0xe01b0ac62e8e6baeULL,0xef03922bdb2f30daULL,0x59f628cb3773fb4bULL,0x7110ebba1ebf017dULL,0x74eb673ecd3b8a88ULL,0xec94342d8627da99ULL,0x722cf4b447209e37ULL,0x5037df312bbd8cdbULL,0x80b208bd4777ea44ULL,0xc56ad99fe6b7c6ULL,0x83a52e03b07a9e47ULL,0x208fe1080b595a64ULL,0xd28fa3adf23f8b23ULL,0x703c34253a74c489ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=45;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_u32(A,&ixa,2); ap_word y=ap_ld_i64(B+((j*8)&63));
      if((y&1)==0) y=ap_add_i64(y,x); else y=ap_xor_i64(y,x);
      x=ap_vreduce_add_vi8(s0);
      y=ap_vmul_vi16(s1,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 380, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<29;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-1); ap_word y=ap_ld_u64(B+((j*8)&63));
      y=ap_addi_i32(y,-11);
      s0=ap_cmov_lt_i16(s0,s0,s0);
      y=ap_vmul_vu16(x,y);
      x=ap_sub_u64(y,s0);
      s0=ap_vmul_vi16(y,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=3;
    for(int j=0;j<(ntrip < 23 ? ntrip : 23);j++){
      ap_word x=ap_ldpi_u64(A,&ixa,2); ap_word y=ap_ld_i16(B+((j*2)&63));
      s1=ap_cmov_ne_i16(s1,y,s1);
      s1=ap_dot_acc_vi32(s1,s0,s1);
      s0=ap_dot_acc_vi16(s0,y,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      y=ap_cmov_gt_i4(x,s0,y);
      x=ap_nand_i32(s1,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
