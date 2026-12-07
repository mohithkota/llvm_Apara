#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x4cdac1b31894f5b6ULL,0xaa30b2deeca51b19ULL,0xdf21d0f6bafcf1aaULL,0xbe4f5eea41e10912ULL,0xe67aad0b6d6f93e1ULL,0xa7cfed9508bdd042ULL,0xe29c0c8c25b4dfb6ULL,0x66950d0ca6c54407ULL,0xa9cd4d13c5ae2d2aULL,0xec240ae8304e8458ULL,0x789dc152b2538eb6ULL,0xf9af3b2d60fafad4ULL,0x2681e698bc1eaeaULL,0xeb82a153d5810865ULL,0xb91e4c583c514518ULL,0x58f0b8352cb5cb6fULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<59;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_i32(B+((j*4)&63));
      s0=ap_mul_u32(s0,y);
      x=ap_cmov_eq_u16(s1,x,x);
      x=ap_cmov_ge_u8(y,s1,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 508, ixb = 16; ap_word s0=1,s1=1;
    for(int j=0;j<55;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-2); ap_word y=ap_ld_i8(B+((j*1)&63));
      x=ap_sub_u16(y,x);
      s0=ap_vreduce_add_vu32(y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=3;
    for(int j=0;j<(ntrip < 63 ? ntrip : 63);j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_u32(B+((j*4)&63));
      s0=ap_xor_i32(y,x);
      if((s0&1)==0) y=ap_add_i64(y,s0); else y=ap_xor_i64(y,s0);
      if((s1&1)==0) x=ap_add_i64(x,y); else x=ap_xor_i64(x,y);
      x=ap_dot_acc_vu32(x,x,s1);
      s1=ap_add_u8(s1,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
