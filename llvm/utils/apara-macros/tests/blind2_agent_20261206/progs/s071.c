#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0x9eba409f822a87dcULL,0x22bbed8cc73abe9ULL,0xfb9c916143d283efULL,0xd278fadc27a004fdULL,0xffbfc2cbc1b49f1bULL,0x436aecf3330344efULL,0x3311b0351634dd0dULL,0xe034ecc8321aa14ULL,0x319d0859982ec535ULL,0x631091d81378455ULL,0xb115be58d002817eULL,0x5d9c876086d7f506ULL,0xd0c8a5d3ee573225ULL,0xc2bb66e675055a82ULL,0x596d51c3214c4929ULL,0x2ab362b6a588a0e6ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=96;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 767, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<29;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-2); ap_word y=ap_ld_u32(B+((j*4)&63));
      y=ap_shl_i32(x,(y)&7);
      x=ap_addi_i64(s0,-6);
      x=ap_and_i8(x,x);
      s1=ap_xor_i64(s1,s1);
      y=ap_shl_u64(y,(s0)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<84;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s0=ap_addi_u32(y,14);
      if((y&1)==0) y=ap_add_i64(y,s0); else y=ap_xor_i64(y,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<(ntrip < 95 ? ntrip : 95);j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_u64(B+((j*8)&63));
      s0=ap_addi_u8(s1,18);
      x=ap_vreduce_max_vi32(s1);
      x=ap_vsub_vu8(s0,x);
      y=ap_nand_u64(y,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
