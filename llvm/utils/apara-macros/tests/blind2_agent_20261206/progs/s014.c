#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0xb3dca50a9daa37e5ULL,0xa6ec39c1c15521b1ULL,0xf0baef3a86f0ce2eULL,0x4567ceb13f372617ULL,0x417a8105bc319994ULL,0xbbeb508f4a800646ULL,0xa8902e3212979bfcULL,0x4d909eb2732242fdULL,0xaf29e6f877744ccaULL,0x658c6762df7142dcULL,0xc70b53bf64d0b50fULL,0x1e4f6f2ae8af30f7ULL,0x3927f7d64375d034ULL,0xe6c648e7deeda8b2ULL,0x5ba8078050cef798ULL,0x42a9ba21cecf4f4eULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=24;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 380, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<22;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-2); ap_word y=ap_ld_i32(B+((j*4)&63));
      s1=ap_nor_u64(s0,y);
      x=ap_shr_i16(s1,(x)&7);
      if((s1&1)==0) s0=ap_add_i64(s0,y); else s0=ap_xor_i64(s0,y);
      s0=ap_vmul_vi32(y,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_i16(A,&ixa,2); ap_word y=ap_ld_u8(B+((j*1)&63));
      s1=ap_vsub_vu8(y,s1);
      s0=ap_vsub_vu8(s1,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 376, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<9;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-2); ap_word y=ap_ld_i16(B+((j*2)&63));
      x=ap_addi_u4(s1,40);
      s0=ap_dot_acc_vu4(s0,s1,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_i8(A,&ixa,2); ap_word y=ap_ld_u64(B+((j*8)&63));
      s0=ap_dot_acc_vi8(s0,s0,s0);
      x=ap_and_i64(y,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
