#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0x269e0d37f2a74de4ULL,0xa6a3a4506513270eULL,0x128b2f330c5c7fd0ULL,0x892f902bd23f0824ULL,0x5d9dc9f81818e811ULL,0xed904759531985dULL,0x81e74ef5e8e25d94ULL,0x99950d836f675ccULL,0x6f03675a1600a35aULL,0x11e20b8f6b0d549bULL,0x1738f7d93d9c1724ULL,0x6cad4a268d116eceULL,0xd3ac94af0f21ddb6ULL,0x1fb17c2390c192cfULL,0x39263059f28c105dULL,0xa09f76b5a170b338ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=2;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_i8(B+((j*1)&63));
      y=ap_dot_acc_vu8(y,y,x);
      y=ap_nand_u32(x,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 766, ixb = 0; ap_word s0=1,s1=2;
    for(int j=0;j<34;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,-2); ap_word y=ap_ld_u64(B+((j*8)&63));
      s0=ap_nand_i64(s0,s1);
      s1=ap_cmov_gt_u4(x,x,s1);
      x=ap_sub_u32(s1,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
