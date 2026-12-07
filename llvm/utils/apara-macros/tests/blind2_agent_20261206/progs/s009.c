#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x5f915ef09cfbac6eULL,0x237751aa4462ebfcULL,0xddd6ff552fa73207ULL,0x1a5ba50ad38835eULL,0x80b65386569c8036ULL,0xe5f6db1d76b67451ULL,0x14b044d79acd8acdULL,0x8de4ab47558298e2ULL,0x9ddcc6f8efb6fbfeULL,0xa78250fb339a476ULL,0x61076dc3ba6ace6cULL,0xb4174a672b5ebaa0ULL,0x73b7a490f23b2cc4ULL,0xb99de255f3868254ULL,0x283b73a66c2ea417ULL,0x3cee5e2c2b1e1885ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=100;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 796, ixb = 0; ap_word s0=1,s1=4;
    for(int j=0;j<55;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-1); ap_word y=ap_ld_i16(B+((j*2)&63));
      s0=ap_cmov_gt_u8(s1,x,s0);
      x=ap_nor_i4(x,y);
      if((s1&1)==0) x=ap_add_i64(x,y); else x=ap_xor_i64(x,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<17;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,1); ap_word y=ap_ld_i8(B+((j*1)&63));
      s1=ap_xnor_i32(x,x);
      x=ap_vmul_vu16(s1,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
