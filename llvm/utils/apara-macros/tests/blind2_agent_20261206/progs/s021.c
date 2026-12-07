#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0xb09490b86b01a1c1ULL,0xa28f5b376b0404f2ULL,0x7aa6540d48007596ULL,0x374cb756d7e11b1bULL,0xcaea0518fd5e5ee3ULL,0xcecf8a1779827b7aULL,0x8330550ff69542b8ULL,0x814d31e82eff2f12ULL,0x3c6e3096870d6796ULL,0xd0722dc9d4d020ULL,0x5efcea76039d74edULL,0x95da5109eeca8c28ULL,0x11bb55f86d9deeeeULL,0xcb33444b25199d60ULL,0x3b74e9fbc056855fULL,0x3b91e572ebe718dfULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 508, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<33;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,-2); ap_word y=ap_ld_u32(B+((j*4)&63));
      y=ap_cmov_ne_i8(s0,x,y);
      y=ap_xnor_u4(x,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=3;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_i32(B+((j*4)&63));
      s1=ap_cmov_le_u8(x,x,s1);
      s0=ap_xor_u16(y,s1);
      s1=ap_dot_acc_vu4(s1,s0,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
