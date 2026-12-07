#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0xe85a1ee9508dbe22ULL,0x6562001dac6289f7ULL,0x34bfeafcec9c82d7ULL,0xd15b2fad18939cb8ULL,0xc23facbc57429306ULL,0xb2c2aa230bce46bdULL,0x595924de2fc885bULL,0x684040dd2a9795dfULL,0x50835b5aa4aec631ULL,0x414d105016416a55ULL,0x56cc21c7fe8a00eaULL,0x46a494ef5b6c07daULL,0x811adf4a21b59358ULL,0x2e24082ced4498bULL,0x939b87e2d815c0f4ULL,0xfb267fe07a6dbc44ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=0;
    for(int j=0;j<49;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      s0=ap_sub_i16(s1,y);
      s0=ap_dot_acc_vu4(s0,x,s0);
      s1=ap_cmov_le_i4(y,s1,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 766, ixb = 8; ap_word s0=1,s1=7;
    for(int j=0;j<16;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,-1); ap_word y=ap_ld_u32(B+((j*4)&63));
      y=ap_mul_i64(s0,y);
      y=ap_vadd_vi8(s1,y);
      y=ap_addi_i4(s0,-6);
      y=ap_mul_i16(x,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<10;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,2); ap_word y=ap_ld_u16(B+((j*2)&63));
      s0=ap_cmov_gt_u4(y,s1,s0);
      s1=ap_cmov_lt_u8(x,x,s1);
      s1=ap_nor_i8(y,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
