#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x3083d49ef945e4b6ULL,0xe706437b5532e8baULL,0xa02337842f5ae757ULL,0x86d3f7d903b07f9aULL,0xb25cae74c4b88787ULL,0xda3c359102001b19ULL,0xaf9f8aa15764a5b4ULL,0x22b0919a76c75c07ULL,0xfde2b5f6395eb6c5ULL,0x1f539270f3ba275bULL,0x23ff579db03528e9ULL,0x2c5eae079a09a699ULL,0x6902e2cb71188289ULL,0xab79e6cc52dcb69fULL,0x23b599a26f9683b4ULL,0x29f12a754e356a17ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=100;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=2;
    for(int j=0;j<36;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,1); ap_word y=ap_ld_i8(B+((j*1)&63));
      s1=ap_shr_u32(s1,(x)&7);
      y=ap_vsub_vi8(x,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=4;
    for(int j=0;j<18;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      x=ap_vreduce_max_vu8(s1);
      s0=ap_dot_acc_vu4(s0,s1,y);
      s1=ap_cmov_eq_i64(s0,s1,s1);
      s0=ap_shl_i4(y,(s1)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<(ntrip < 49 ? ntrip : 49);j++){
      ap_word x=ap_ldpi_i64(A,&ixa,2); ap_word y=ap_ld_u64(B+((j*8)&63));
      x=ap_dot_acc_vu16(x,y,y);
      x=ap_shl_u16(y,(s1)&7);
      s0=ap_xnor_u64(s0,x);
      x=ap_shl_u4(y,(s0)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
