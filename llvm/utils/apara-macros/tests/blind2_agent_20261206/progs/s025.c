#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0xed4202edc4bb895cULL,0xd7ec202ad7f20e07ULL,0x36cbb40403ed3511ULL,0xdf28434dee544eebULL,0xa2ef283a4e0433b7ULL,0xada35d1793bfb39ULL,0xf3f5fa17dba8b615ULL,0x41747c23c1e3efacULL,0x4e4f86d708e369b0ULL,0x6c90847f9092a4d9ULL,0x96a8dab3189d51ecULL,0x1fd8218adbcf34d8ULL,0xafca1560936e0b4fULL,0xd50db719ba9e5c47ULL,0x8327575b32776feaULL,0xcb61c8adf6a6c411ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 796, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<35;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-2); ap_word y=ap_ld_u16(B+((j*2)&63));
      s1=ap_vadd_vi8(y,y);
      x=ap_vmul_vi16(x,y);
      s1=ap_nor_u16(y,s1);
      x=ap_cmov_ge_i64(s1,s1,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 796, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<6;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-1); ap_word y=ap_ld_u32(B+((j*4)&63));
      x=ap_shl_i16(y,(x)&7);
      if((y&1)==0) y=ap_add_i64(y,y); else y=ap_xor_i64(y,y);
      if((s0&1)==0) y=ap_add_i64(y,y); else y=ap_xor_i64(y,y);
      s0=ap_cmov_lt_u16(s1,s0,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 792, ixb = 0; ap_word s0=1,s1=4;
    for(int j=0;j<29;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-1); ap_word y=ap_ld_u32(B+((j*4)&63));
      x=ap_mul_u64(x,y);
      x=ap_add_u32(x,s0);
      y=ap_addi_u64(x,-10);
      s0=ap_mul_i64(s1,y);
      y=ap_shl_i8(x,(y)&7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
