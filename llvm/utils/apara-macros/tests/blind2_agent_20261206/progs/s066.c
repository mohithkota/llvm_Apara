#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0x6f4124814fde580fULL,0x3f0a3984ec7d4222ULL,0x721876c8c975ccd5ULL,0x418ef89a4b4648a8ULL,0xdc8a5da4fa7ad3f5ULL,0x8f78af9bc8863285ULL,0xbe8964d1185e5ea5ULL,0xed308edfdda2d23eULL,0x7eb2f026d7ebb4e4ULL,0x77f216ad2f29bda5ULL,0x20c1cde385c77bb7ULL,0xc8c615dbeac97d89ULL,0x11cabb59b74f465dULL,0x5d06e09ab6e6b625ULL,0x2acf34a7ba68cc08ULL,0xba69f49c684b7714ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 383, ixb = 8; ap_word s0=1,s1=7;
    for(int j=0;j<13;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-1); ap_word y=ap_ld_i16(B+((j*2)&63));
      y=ap_cmov_lt_i8(s1,s0,y);
      s1=ap_sub_i64(s0,s0);
      x=ap_xor_u16(s0,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 383, ixb = 16; ap_word s0=1,s1=7;
    for(int j=0;j<11;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-2); ap_word y=ap_ld_u32(B+((j*4)&63));
      x=ap_addi_u4(y,-11);
      s0=ap_addi_u64(s0,45);
      s0=ap_vsub_vi8(x,y);
      x=ap_nor_i4(s0,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<11;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_i32(B+((j*4)&63));
      x=ap_mul_u32(x,s1);
      s0=ap_vsub_vu32(y,x);
      s0=ap_mul_u8(s1,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
