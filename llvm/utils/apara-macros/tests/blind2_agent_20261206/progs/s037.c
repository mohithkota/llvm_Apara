#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0x9e293641ef70b4c0ULL,0xd7881003aa59ce1eULL,0xd5a5167bbf2eb110ULL,0x83d833a9a269d132ULL,0xa18bb42f0912b8e3ULL,0x5e85d8b3fbd5a293ULL,0x872c3a65700fdb1cULL,0x1b9c7ec8ca032fa5ULL,0xaed5ce80fb85a89cULL,0x99c566c674f47996ULL,0x482c3495cba859a0ULL,0x60ea264fecde8b73ULL,0xbc731dd6f91ae57cULL,0x71a1f3d76c58bca5ULL,0xf5a965f924f7408aULL,0xf8a43b14ccd8904eULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=48;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 380, ixb = 24; ap_word s0=1,s1=9;
    for(int j=0;j<23;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-2); ap_word y=ap_ld_i16(B+((j*2)&63));
      s1=ap_cmov_eq_i4(x,y,s1);
      y=ap_add_u4(s0,x);
      x=ap_vadd_vu32(y,x);
      x=ap_vreduce_max_vu4(y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_i32(B+((j*4)&63));
      s1=ap_mul_u4(y,x);
      x=ap_vmul_vi16(x,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
