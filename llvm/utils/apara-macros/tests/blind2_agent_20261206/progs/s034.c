#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0x7158ab795f38183ULL,0x3ab434fed7e439feULL,0x7a81949e60d9347ULL,0x6399227ae1d6f9f5ULL,0xf45ed8c55d5cb422ULL,0x108797d6f2e7351dULL,0xf49b20846c9025f8ULL,0x57548d5f4e620f38ULL,0x9584375618334edcULL,0xd291a42182fd5645ULL,0x18b3cf3527a280ccULL,0x58d9e5b64633e8a5ULL,0x6037d09c4f5255ULL,0x27aae362c6c0ac72ULL,0x861abd5dc0ae6995ULL,0xcd1d47f2161e84d3ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=96;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 767, ixb = 16; ap_word s0=1,s1=6;
    for(int j=0;j<15;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,-1); ap_word y=ap_ld_i8(B+((j*1)&63));
      y=ap_nor_u32(s1,y);
      x=ap_vsub_vi32(y,x);
      y=ap_vsub_vi32(s0,y);
      s1=ap_vsub_vi32(x,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u8(A,&ixa,1); ap_word y=ap_ld_i32(B+((j*4)&63));
      s0=ap_vmul_vu32(y,s1);
      x=ap_vreduce_min_vi4(s1);
      y=ap_nor_u4(s0,y);
      s0=ap_vmul_vu16(s0,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=4;
    for(int j=0;j<10;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s1=ap_vadd_vi8(y,s0);
      s0=ap_vmul_vu8(y,y);
      s1=ap_vreduce_max_vu32(s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
