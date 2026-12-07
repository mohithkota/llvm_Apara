#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x9530fcd9d6fd1d9bULL,0x37e06c7b2ebe5794ULL,0x2ad61d54ff8f735cULL,0x2b5c138b31b03dd5ULL,0xae80b07aabbf3b84ULL,0xb4b4e566177f53c2ULL,0xffada062c1fb0cf7ULL,0xce6f291a26bb9d18ULL,0x488b09acb4e16c74ULL,0xec13f9abb97582c6ULL,0x341123cc414d39dULL,0x77bf23b970fe21e4ULL,0xb895579cdda3426bULL,0xa29af482fce799cdULL,0x7362bea1d978d8cULL,0x2b2cbd4c84533247ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 792, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<10;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s0=ap_cmov_ne_i4(s0,x,s0);
      x=ap_shr_i8(s0,(s0)&7);
      s0=ap_or_u32(y,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 792, ixb = 16; ap_word s0=1,s1=7;
    for(int j=0;j<36;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-2); ap_word y=ap_ld_i16(B+((j*2)&63));
      s0=ap_cmov_le_i32(y,s1,s0);
      y=ap_dot_acc_vu4(y,y,x);
      y=ap_or_u8(y,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=3;
    for(int j=0;j<52;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,2); ap_word y=ap_ld_u16(B+((j*2)&63));
      s1=ap_nand_i8(s1,s0);
      s1=ap_xnor_u16(s0,s1);
      y=ap_dot_acc_vu4(y,s1,s1);
      s0=ap_sub_u64(s0,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 799, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<5;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-2); ap_word y=ap_ld_u8(B+((j*1)&63));
      s0=ap_add_u8(s1,s0);
      x=ap_shl_i32(s1,(s1)&7);
      y=ap_addi_i16(y,-44);
      y=ap_add_u32(x,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
