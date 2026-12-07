#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0x217f871cbe0ae8faULL,0x98e616ec8bb01460ULL,0x2d94628bb64ba4fdULL,0x21eb4e0839f5c88eULL,0x76cf29a6a34faab9ULL,0x6ae5bc08c37f0ce8ULL,0x369cbd3f35fef587ULL,0x6444f53b24f1e3cdULL,0xd79e9be529b21b6cULL,0x218feaa6f488c78dULL,0x3005a6589b3d2f10ULL,0x71daa8c3383ac78ULL,0x3d693da968311de3ULL,0x1850f2ab11cda0b8ULL,0xfc17ebbe6b9ee2b3ULL,0x5086afabe5db963bULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 380, ixb = 0; ap_word s0=1,s1=3;
    for(int j=0;j<19;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-2); ap_word y=ap_ld_u8(B+((j*1)&63));
      x=ap_shr_i8(s0,(s0)&7);
      s0=ap_dot_acc_vi8(s0,y,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=3;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      x=ap_and_i32(y,s1);
      s1=ap_sub_u16(s0,s0);
      y=ap_addi_u32(y,7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
