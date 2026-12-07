#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x909e406084250764ULL,0x8ee24acb8cd272e0ULL,0x96bee1c3cabf5f78ULL,0xcd00057b4414ca7cULL,0xf7853c88cdc00154ULL,0xac30337be09a37d7ULL,0xcf0ddb57c3208fadULL,0x91fd87f0182efaacULL,0x78b40cbd85cda50aULL,0xd69cdc9028ad5da1ULL,0xfef68507d4873d53ULL,0x9294bf5313fac390ULL,0xa18bbf33aafd3633ULL,0xfe938ef56a3be19ULL,0xdcb1390c0b2351f3ULL,0xa44ca1ff06ac42b9ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 796, ixb = 0; ap_word s0=1,s1=2;
    for(int j=0;j<66;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-1); ap_word y=ap_ld_i32(B+((j*4)&63));
      x=ap_or_i16(s0,s1);
      y=ap_cmov_le_i16(y,y,y);
      s0=ap_vsub_vi32(x,s1);
      s0=ap_cmov_ge_i16(x,x,s0);
      x=ap_cmov_eq_u16(s0,s0,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=3;
    for(int j=0;j<33;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      x=ap_shl_u32(x,(x)&7);
      x=ap_cmov_gt_u32(s1,x,x);
      x=ap_nor_u8(x,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
