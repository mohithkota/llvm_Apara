#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0xdb54e35fd802db89ULL,0x16b4aa2775bd5125ULL,0x60e0445620cbf68aULL,0xc95d61b08ce66d9ULL,0xa658d453f3c0a0e5ULL,0x306e7b4336539dc5ULL,0x4f17b9ba2c80a15fULL,0xd1930214152d01e6ULL,0xdfb649ffa231e76ULL,0x274e53be691ed392ULL,0x4d22ac045a54d551ULL,0xcfc3ed468f8d17f4ULL,0x79b68a2733c1b3f1ULL,0xa04b8761c93bf9a6ULL,0xe6a24f73b50a7691ULL,0x3ad63d44ed9ede68ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=8;
    for(int j=0;j<64;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,1); ap_word y=ap_ld_i8(B+((j*1)&63));
      y=ap_vadd_vu32(s0,s1);
      x=ap_vsub_vu8(y,y);
      x=ap_addi_u16(s1,25);
      y=ap_dot_acc_vu4(y,s1,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=2;
    for(int j=0;j<(ntrip < 99 ? ntrip : 99);j++){
      ap_word x=ap_ldpi_i16(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      s0=ap_addi_u8(s1,13);
      s0=ap_add_u32(s0,y);
      x=ap_vsub_vi8(s1,x);
      x=ap_dot_acc_vu32(x,s1,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
