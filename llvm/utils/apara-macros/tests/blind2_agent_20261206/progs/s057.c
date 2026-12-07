#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0x96f5b0ee5e250242ULL,0x4f18db99af49740ULL,0x839dc54e399029b4ULL,0xfa057b26523b7841ULL,0x4a4d9d417a343f8dULL,0xf96678d0fbf04763ULL,0xa2d2f0416fe1ba56ULL,0xe24cfa40d55abb44ULL,0x509225a60c2e6a3ULL,0xbc532a3dddb3e957ULL,0x8446b9e52a539dccULL,0x9ab664e7e991c954ULL,0x60c3454a5f71aadaULL,0xfa1aed9f65ef8147ULL,0xa7c0350e1bdc447aULL,0xb9bf7bcbe1cb9068ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 376, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<9;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-2); ap_word y=ap_ld_u8(B+((j*1)&63));
      s1=ap_addi_u4(s1,23);
      s0=ap_dot_acc_vu16(s0,y,y);
      x=ap_cmov_ne_u16(s1,s1,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 380, ixb = 24; ap_word s0=1,s1=8;
    for(int j=0;j<26;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-2); ap_word y=ap_ld_i8(B+((j*1)&63));
      s0=ap_xor_u64(s0,s0);
      y=ap_vreduce_add_vi4(x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s0=ap_vreduce_add_vi16(x);
      y=ap_addi_i4(y,-37);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=2;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_i32(B+((j*4)&63));
      s1=ap_dot_acc_vi16(s1,s1,y);
      y=ap_vreduce_add_vi4(x);
      x=ap_vreduce_min_vu4(s1);
      s0=ap_cmov_ge_u8(y,s0,s0);
      s1=ap_vmul_vi32(s1,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
