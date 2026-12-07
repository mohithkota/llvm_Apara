#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0xe149bd090df53245ULL,0x8338ed48b9c4f771ULL,0xdae986e77bde5cf6ULL,0x5efb4f12f114c653ULL,0x8b7c28568279da5ULL,0x23e8c5ffeb53825fULL,0xfb7e85ec28bde8ffULL,0xcc798bc1fea9e9ffULL,0xd49f93bd69b906e3ULL,0xf71af8d72ee2d18cULL,0x708783d55899f364ULL,0x4a1edea17bd6acULL,0x8b4c750b08c0f3a4ULL,0x701cd368631e7da6ULL,0x3cbc19ac02d7a7daULL,0x28b4711e11c2214eULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=93;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 760, ixb = 24; ap_word s0=1,s1=1;
    for(int j=0;j<36;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-1); ap_word y=ap_ld_u8(B+((j*1)&63));
      y=ap_cmov_ge_u32(s0,y,y);
      x=ap_cmov_lt_i16(y,s0,x);
      x=ap_addi_i32(s1,-50);
      y=ap_mul_i8(s1,s1);
      y=ap_vreduce_max_vi32(x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 764, ixb = 8; ap_word s0=1,s1=8;
    for(int j=0;j<26;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-2); ap_word y=ap_ld_i16(B+((j*2)&63));
      y=ap_addi_u32(s1,37);
      x=ap_addi_i16(s1,-45);
      s0=ap_vreduce_add_vu16(x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 764, ixb = 8; ap_word s0=1,s1=4;
    for(int j=0;j<53;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-2); ap_word y=ap_ld_i16(B+((j*2)&63));
      y=ap_shl_i8(y,(y)&7);
      y=ap_cmov_lt_i64(y,s0,y);
      s0=ap_add_i8(y,x);
      if((y&1)==0) s0=ap_add_i64(s0,y); else s0=ap_xor_i64(s0,y);
      x=ap_mul_u8(s0,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
