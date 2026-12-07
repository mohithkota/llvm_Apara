#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0x15ba2bdd177219d3ULL,0xd5e341245c6e4337ULL,0xbc6887782b491044ULL,0xab73738fcf1822ffULL,0x4ee207f8da94e3e8ULL,0x9b1f282e4067c358ULL,0x9b575bd13653f8ddULL,0x94c9c9500925e474ULL,0x288bc781ae662675ULL,0x6e405d93ffed9235ULL,0x64be8049a372db8fULL,0xb91751dacdbd47d3ULL,0xfeac7eb7dc38f519ULL,0xf30b94fa82523e86ULL,0x8b4f2fc15f3f57ebULL,0x71e1f6d2ef8acd12ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_i8(A,&ixa,2); ap_word y=ap_ld_i8(B+((j*1)&63));
      x=ap_dot_acc_vi16(x,y,y);
      y=ap_nand_u8(y,s0);
      s0=ap_vreduce_max_vi16(s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 380, ixb = 16; ap_word s0=1,s1=7;
    for(int j=0;j<20;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-2); ap_word y=ap_ld_u64(B+((j*8)&63));
      y=ap_vsub_vu32(s1,s1);
      s0=ap_addi_i64(s0,40);
      y=ap_addi_u16(s1,15);
      x=ap_vadd_vu32(x,s0);
      y=ap_sub_u32(x,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<8;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,1); ap_word y=ap_ld_i64(B+((j*8)&63));
      x=ap_vadd_vi8(y,x);
      s0=ap_mul_i16(x,s0);
      x=ap_vreduce_add_vi16(x);
      x=ap_shr_u4(x,(s0)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
