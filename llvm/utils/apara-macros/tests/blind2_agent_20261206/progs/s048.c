#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0x8e91579a21c3a39eULL,0x88e7e802b627ef1dULL,0xcb0cad1e4d604263ULL,0x815c2a41f03615cbULL,0xb6c006b43155fd43ULL,0x6f945d78c3117314ULL,0x27969b142a677c0bULL,0xce8b1ad2f7517cbcULL,0xa8490f89dfa4ccb4ULL,0x7e3a82b21b8666f7ULL,0x386c206fa6399a75ULL,0xc323a6a737d214f4ULL,0x8e7af51f82f83e7aULL,0x8232a8ddd9adef0eULL,0x78c71ee427a88c33ULL,0x727ba0237942916ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=96;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 766, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<91;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,-1); ap_word y=ap_ld_i32(B+((j*4)&63));
      y=ap_shr_i64(s0,(x)&7);
      s0=ap_cmov_ne_u8(s0,y,s0);
      x=ap_xor_i8(s1,s0);
      x=ap_sub_i32(s0,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 766, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<89;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,-2); ap_word y=ap_ld_u64(B+((j*8)&63));
      s1=ap_vsub_vu8(s0,x);
      y=ap_cmov_ge_i32(y,s0,y);
      y=ap_addi_i16(y,-15);
      s1=ap_shl_u16(s1,(s1)&7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=1;
    for(int j=0;j<(ntrip < 95 ? ntrip : 95);j++){
      ap_word x=ap_ldpi_i8(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      s1=ap_dot_acc_vi8(s1,s1,x);
      y=ap_vadd_vi32(y,x);
      s0=ap_add_u4(s1,x);
      x=ap_shl_u16(s1,(s1)&7);
      x=ap_and_i16(x,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
