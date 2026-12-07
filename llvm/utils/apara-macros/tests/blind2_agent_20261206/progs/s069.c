#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0xcd28037c1888cb25ULL,0x1111a84e2abaedc8ULL,0x5838d9c49ae965abULL,0xeb7d143553fa2b46ULL,0xdf81860aea24b03eULL,0xcb756907c9bdb7c8ULL,0x8c98b8abdd5cb6dbULL,0x76fe3db26a1ed026ULL,0x6da81955d42f00f4ULL,0x7009bc929129e508ULL,0x84fa47b3d4a31089ULL,0x8f59ba555239d6d5ULL,0xcf06f7ed8c57e720ULL,0x2457398b70b64f28ULL,0xfe5ac3866985d242ULL,0x107925506461b816ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=1;
    for(int j=0;j<18;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_i64(B+((j*8)&63));
      s0=ap_vadd_vi8(x,s0);
      y=ap_and_i64(x,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<22;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,2); ap_word y=ap_ld_i16(B+((j*2)&63));
      s1=ap_nand_i32(s0,y);
      y=ap_or_u8(y,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 380, ixb = 24; ap_word s0=1,s1=0;
    for(int j=0;j<9;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-2); ap_word y=ap_ld_u8(B+((j*1)&63));
      x=ap_addi_u4(s1,13);
      s1=ap_shl_u64(x,(s1)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
