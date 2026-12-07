#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0xf658f7a75ed34fe5ULL,0x205738d16018366cULL,0xb46ee1da317017a6ULL,0x15ceb3a10b3510b0ULL,0x3f584ad4230824d2ULL,0xffc6e35ccfaf0010ULL,0x359b154881a0d5b3ULL,0xa4517d6c6694f229ULL,0x7589ca4a07c15471ULL,0x74007cb47cc661e9ULL,0x7eb72f8263f65da8ULL,0x31360a4092b850adULL,0xd49d0ac1e5b80638ULL,0x16edc5d467164890ULL,0x3bf36a147c2f7ad0ULL,0x51e2670c24f6aa8ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 508, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<51;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-1); ap_word y=ap_ld_u64(B+((j*8)&63));
      x=ap_cmov_lt_i32(s1,x,x);
      y=ap_cmov_le_i8(s1,y,y);
      y=ap_dot_acc_vi16(y,x,s1);
      s0=ap_shr_u8(s1,(s1)&7);
      s0=ap_nand_u32(x,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=5;
    for(int j=0;j<37;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,2); ap_word y=ap_ld_i32(B+((j*4)&63));
      y=ap_shr_i4(s0,(s0)&7);
      s1=ap_vadd_vu32(s1,s0);
      y=ap_vadd_vi32(y,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=6;
    for(int j=0;j<19;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      x=ap_dot_acc_vi8(x,s0,x);
      s1=ap_cmov_ne_i16(s0,y,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
