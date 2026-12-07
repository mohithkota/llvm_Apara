#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0xac8be7d742840d2bULL,0xd96e5adfa2beee31ULL,0x19fcfc64e7aa8576ULL,0x53d23c0bdf43efb2ULL,0xe7ca430e92ac3d42ULL,0x6e82a012b5c5cd1ULL,0x6820212c69599354ULL,0x1333bc1cfe6c2b03ULL,0x20050ed31a6e72b9ULL,0x7972a36d51b31a6cULL,0x94a67f00f335c357ULL,0x6977a41b730bed9cULL,0x332726d0356a4152ULL,0xa0187b4d51209e8fULL,0xae6ac4a9e89c5bc7ULL,0x542861cd55e7d67eULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_u32(B+((j*4)&63));
      s0=ap_mul_u64(s0,s0);
      y=ap_and_u64(x,s0);
      s0=ap_mul_u4(x,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<18;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,2); ap_word y=ap_ld_i32(B+((j*4)&63));
      y=ap_shl_u64(s1,(s0)&7);
      y=ap_mul_i8(y,s1);
      s0=ap_nor_u16(s0,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
