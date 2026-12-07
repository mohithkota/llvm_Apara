#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0x7cef6aa36aedcf4aULL,0x14f60b7a41f60be0ULL,0x56b73cfe4d9dff97ULL,0x128474940587212aULL,0x2d347897bf8322aULL,0x48aa69a31d6608f7ULL,0x1e22010bcec2d5efULL,0x4fa0336cf4d26f48ULL,0xbe541a11dafccd9fULL,0x9274947a638caa5ULL,0x9ffbe863e62d3f4cULL,0x2290176e110edc17ULL,0xcb89c9f745869e99ULL,0xbca9e904e565da21ULL,0x3604c54227749d9fULL,0xd91b8be9fe19dbb5ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=5;
    for(int j=0;j<9;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,1); ap_word y=ap_ld_u32(B+((j*4)&63));
      s0=ap_vsub_vu32(x,s0);
      if((s0&1)==0) s1=ap_add_i64(s1,x); else s1=ap_xor_i64(s1,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=4;
    for(int j=0;j<7;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      s1=ap_vmul_vi8(s1,y);
      s0=ap_dot_acc_vu8(s0,x,x);
      s0=ap_add_u8(y,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 766, ixb = 24; ap_word s0=1,s1=7;
    for(int j=0;j<78;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,-2); ap_word y=ap_ld_i8(B+((j*1)&63));
      s1=ap_add_i16(y,y);
      x=ap_shl_u64(s0,(s1)&7);
      x=ap_mul_u8(x,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
