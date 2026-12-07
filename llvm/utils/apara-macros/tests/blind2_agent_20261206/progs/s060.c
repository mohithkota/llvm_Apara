#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0x93f50c2c488e44f9ULL,0x43ff8b2b277582f0ULL,0xced246923aca69e7ULL,0x779b8c2f7bc71cd2ULL,0x55200497e2a099baULL,0xe591941ff9ace5c1ULL,0xcadb831b0a8a5b5aULL,0xdc0fa4baeb954eefULL,0xaa72c4de1799c361ULL,0x2f7a4b6bdb8e6e7fULL,0x63d25b1a276f66daULL,0x3d4b3e220be37d21ULL,0xcb0a7cf9a38cfdffULL,0x259e3c8e6453472ULL,0xca615531699792c2ULL,0x2ab1db36b9e9181cULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=93;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 764, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<77;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-2); ap_word y=ap_ld_i8(B+((j*1)&63));
      x=ap_and_i16(y,s0);
      y=ap_vreduce_min_vi8(s0);
      s1=ap_dot_acc_vi8(s1,s1,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=8;
    for(int j=0;j<16;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,1); ap_word y=ap_ld_i8(B+((j*1)&63));
      s0=ap_shr_u16(s1,(y)&7);
      s1=ap_shr_u32(s1,(x)&7);
      x=ap_xnor_u8(y,s1);
      s1=ap_sub_i4(s1,x);
      y=ap_dot_acc_vu8(y,y,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=0;
    for(int j=0;j<5;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_i32(B+((j*4)&63));
      x=ap_vreduce_add_vu4(s1);
      s0=ap_add_i16(y,s0);
      s0=ap_addi_i32(s1,17);
      x=ap_add_u32(y,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
