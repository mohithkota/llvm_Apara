#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0xc320a4737c2b3abeULL,0x96d373742f9a039ULL,0x254499c7001d9a88ULL,0x9623d7cfa9ae7a34ULL,0xf72c2c2678629522ULL,0xbc1e3ac1c27db4ecULL,0x51c342505f877031ULL,0x59a91e1c527e279ULL,0x7d24b39645cf8aa4ULL,0x32b7228fcd4a5557ULL,0xdf5ca32ebad5ccc2ULL,0xe91b4ad169fc5360ULL,0x8a0c510089ce5ef7ULL,0x181e290aae9af169ULL,0x903c2ac9316774feULL,0xb313fc7e8db9b92cULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=1;
    for(int j=0;j<28;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,2); ap_word y=ap_ld_u32(B+((j*4)&63));
      x=ap_vreduce_min_vi32(s0);
      y=ap_addi_u32(s0,23);
      y=ap_cmov_le_u8(x,s0,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 382, ixb = 0; ap_word s0=1,s1=4;
    for(int j=0;j<48;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,-2); ap_word y=ap_ld_i16(B+((j*2)&63));
      y=ap_vreduce_add_vi32(s1);
      y=ap_addi_i4(x,32);
      s1=ap_xnor_u8(s0,s0);
      y=ap_nor_u64(s1,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 380, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<20;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-1); ap_word y=ap_ld_i16(B+((j*2)&63));
      s1=ap_vsub_vi32(s1,x);
      y=ap_vreduce_min_vu4(s1);
      x=ap_vmul_vi8(y,x);
      s0=ap_xnor_u16(s0,y);
      s1=ap_nand_i64(s0,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
