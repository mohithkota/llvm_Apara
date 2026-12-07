#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0xd2e270f91fc64186ULL,0x4d70481547b4370dULL,0xd9476dc26e42800fULL,0xaff15e4c0453377dULL,0x5ef39b377f89b8c2ULL,0x4e2b2fd5f3b83b29ULL,0x9859778a6db61079ULL,0x46271d27d582b559ULL,0x89969decf5c4497cULL,0x6f74a7ae05392240ULL,0xbe7ea2ac0356a08dULL,0x5b62a5806f9e2874ULL,0xebc49189f5bd6d5bULL,0x59b7cf227459a938ULL,0x36b8df02cc34fbc0ULL,0xb9182228abeacde4ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=64;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=4;
    for(int j=0;j<(ntrip < 31 ? ntrip : 31);j++){
      ap_word x=ap_ldpi_u64(A,&ixa,2); ap_word y=ap_ld_i32(B+((j*4)&63));
      x=ap_addi_u32(s1,49);
      s1=ap_xor_i32(y,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 511, ixb = 0; ap_word s0=1,s1=3;
    for(int j=0;j<41;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-1); ap_word y=ap_ld_i32(B+((j*4)&63));
      y=ap_cmov_ne_u32(s0,x,y);
      y=ap_cmov_eq_u8(y,y,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=3;
    for(int j=0;j<35;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_i64(B+((j*8)&63));
      y=ap_vmul_vu32(s1,y);
      s1=ap_mul_u32(s1,y);
      x=ap_addi_u4(s0,-7);
      y=ap_and_u64(x,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
