#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x4423f60ddb0eda40ULL,0xa32d60b15d357ffeULL,0x3e13272ee40c58c9ULL,0x79219369b14a81b5ULL,0xf867f338c453b92eULL,0x15cee28d547e1371ULL,0x513fbea089daa17bULL,0xad2b6e443971d00bULL,0x15d25ff68e83a364ULL,0x273fd14bee272ba5ULL,0xd34525ba58e0aff5ULL,0xfacf1de91937f9a9ULL,0x51c02d6658f6f004ULL,0x3060458c38ee2c06ULL,0xf8ed95981198da73ULL,0x54340c5edd4053c7ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=0;
    for(int j=0;j<47;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      y=ap_nand_i64(s1,x);
      s0=ap_shl_u32(s1,(y)&7);
      s1=ap_dot_acc_vu16(s1,s1,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 796, ixb = 8; ap_word s0=1,s1=0;
    for(int j=0;j<71;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-2); ap_word y=ap_ld_u64(B+((j*8)&63));
      y=ap_mul_u64(s1,s1);
      s1=ap_and_u4(y,s0);
      y=ap_or_u32(x,x);
      s1=ap_vadd_vu8(s1,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=5;
    for(int j=0;j<(ntrip < 99 ? ntrip : 99);j++){
      ap_word x=ap_ldpi_i8(A,&ixa,1); ap_word y=ap_ld_i8(B+((j*1)&63));
      s0=ap_dot_acc_vi16(s0,s1,x);
      x=ap_vadd_vi16(x,x);
      s0=ap_xor_i4(y,x);
      s0=ap_add_i16(x,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 796, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<24;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-2); ap_word y=ap_ld_u16(B+((j*2)&63));
      s0=ap_addi_i4(s0,-32);
      y=ap_dot_acc_vi8(y,s1,s0);
      x=ap_sub_u32(s1,s0);
      s1=ap_nand_i64(x,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
