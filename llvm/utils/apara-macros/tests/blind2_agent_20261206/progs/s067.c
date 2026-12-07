#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0xc4189fcd1db84aa9ULL,0xf8db217c688bf8caULL,0x6a50a78377b71249ULL,0xf1e366b0445044baULL,0x6df1823c98aac605ULL,0x9f22178c7cdfb92bULL,0xeb6158f3472cb3c8ULL,0x34293a51e3a7acaaULL,0xa2c763da4d00270ULL,0x2d40db9baa57d4e1ULL,0x8f4f73f49b8fea6ULL,0x708088f228734e9eULL,0x1f7e144b2e5f0f6cULL,0x1873e214aec79e7eULL,0x4ee77a4f7dbf5175ULL,0x66946f403e896e84ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 383, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<15;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-2); ap_word y=ap_ld_u32(B+((j*4)&63));
      s0=ap_cmov_gt_u8(s1,x,s0);
      s0=ap_dot_acc_vi32(s0,x,s1);
      y=ap_nand_i8(x,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 383, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<36;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-2); ap_word y=ap_ld_u8(B+((j*1)&63));
      x=ap_cmov_ne_u8(s1,s0,x);
      y=ap_add_i16(s1,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<(ntrip < 23 ? ntrip : 23);j++){
      ap_word x=ap_ldpi_u64(A,&ixa,2); ap_word y=ap_ld_i64(B+((j*8)&63));
      x=ap_cmov_lt_i8(s0,x,x);
      x=ap_dot_acc_vi16(x,y,s1);
      x=ap_cmov_ge_u32(s0,y,x);
      x=ap_and_i16(s0,s0);
      s0=ap_mul_i8(x,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 382, ixb = 8; ap_word s0=1,s1=1;
    for(int j=0;j<46;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,-2); ap_word y=ap_ld_u16(B+((j*2)&63));
      s1=ap_vsub_vi32(x,x);
      x=ap_vreduce_max_vu32(s0);
      s1=ap_cmov_lt_u32(s0,s0,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
