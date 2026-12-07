#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0xd4c6eb9c93310674ULL,0x5a357cb10b07502eULL,0xf0896d26b0d4ff7ULL,0x792c309bf8d2074aULL,0xba6a185b482aa70aULL,0xadb183dfd131eea3ULL,0x108d20218e655463ULL,0x7f3c7ee5c9c4951fULL,0x322822a1e8fe797fULL,0x8d7675265c8f8f7ULL,0xfac86db8a7de4313ULL,0xb472b1cecea06ad5ULL,0x5c68851fc293a3ebULL,0xc6a7e82c01077c2bULL,0xca88f88ac7ae2be5ULL,0x1e97c19e4043fe2ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 766, ixb = 24; ap_word s0=1,s1=2;
    for(int j=0;j<29;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,-1); ap_word y=ap_ld_i8(B+((j*1)&63));
      y=ap_nor_u32(y,y);
      y=ap_xor_u16(y,s1);
      y=ap_shl_u16(s0,(x)&7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 766, ixb = 0; ap_word s0=1,s1=4;
    for(int j=0;j<12;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,-2); ap_word y=ap_ld_i8(B+((j*1)&63));
      x=ap_cmov_ge_u8(x,x,x);
      x=ap_cmov_ge_i64(s0,s1,x);
      s0=ap_add_u4(y,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<17;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,1); ap_word y=ap_ld_u32(B+((j*4)&63));
      s1=ap_nand_i64(s1,y);
      s1=ap_vsub_vi8(s1,s1);
      x=ap_vadd_vu16(x,y);
      y=ap_or_u16(s0,y);
      s0=ap_shl_u4(s0,(x)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
