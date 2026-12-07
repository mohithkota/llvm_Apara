#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0xeec183b615a8f48fULL,0xf21c40c5a689ee27ULL,0x5d3819175a29378ULL,0xd8cf8c9322dc0816ULL,0xb6e1294a4cc772c3ULL,0xae0dab5c05f4daecULL,0x2b503709f26c93aULL,0xd40c3f24ed33a448ULL,0x60d5c8657c24a5a2ULL,0xce7a94cc7c2647d8ULL,0x893ac0cfe6a94b13ULL,0xc2e3f1a84c319359ULL,0xba870e1d2842872fULL,0x56c2c7229522fa48ULL,0xab73a121fcffc697ULL,0xf80f6e982d286283ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<24;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      s0=ap_mul_u8(x,x);
      s0=ap_xnor_u32(x,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 508, ixb = 24; ap_word s0=1,s1=9;
    for(int j=0;j<49;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-2); ap_word y=ap_ld_u8(B+((j*1)&63));
      y=ap_dot_acc_vi16(y,s0,s0);
      s1=ap_vadd_vu16(y,y);
      x=ap_dot_acc_vu8(x,y,s0);
      s1=ap_addi_i8(s0,-49);
      s1=ap_dot_acc_vi4(s1,x,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
