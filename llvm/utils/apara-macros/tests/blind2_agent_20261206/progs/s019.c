#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0xe539a78bc8eff346ULL,0x1ee57012853d452fULL,0x331241a982f11ec0ULL,0x58e00e8c64beb012ULL,0x877994afff2f6504ULL,0x95af4c654a13d22eULL,0x9851e4d525f45a82ULL,0x1b901e7842d60baaULL,0x6970159142ac030cULL,0xf7cf5a6c53ce530eULL,0xd5a262c84495ce11ULL,0xc5f6ffa81b8e8d8dULL,0xe5aefe755353f361ULL,0x5da31934fa1f5f5ULL,0x9e1b43fd91b9b6a2ULL,0xe10fadcb339e15b1ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=48;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 382, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<9;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,-1); ap_word y=ap_ld_u64(B+((j*8)&63));
      s0=ap_vreduce_min_vi16(s1);
      x=ap_addi_i32(s1,-1);
      x=ap_xnor_u16(y,s1);
      x=ap_xnor_u16(s1,s1);
      s1=ap_addi_u32(s1,-27);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=2;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_i64(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      y=ap_nand_u16(s1,s0);
      y=ap_or_u8(x,x);
      s1=ap_add_i16(x,s1);
      x=ap_vadd_vi16(s0,x);
      y=ap_vmul_vu8(s1,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
