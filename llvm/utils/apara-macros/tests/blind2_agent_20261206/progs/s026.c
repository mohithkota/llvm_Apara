#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x34854702a8d42934ULL,0x99cb381b6eb58eeaULL,0xe87a5538b4486c5ULL,0xc6bd788120bc3fd7ULL,0xc3b072e1f37fe7b9ULL,0xaaf3a947a2d4f33ULL,0xaef2f88abaec8076ULL,0x80b367149f97c413ULL,0xa2ac704c2bef1f6bULL,0xf427d2bb6dfa23e7ULL,0xfc9c24293e113028ULL,0x68bd7159bf6bbb58ULL,0xd819c90fb79bcd23ULL,0xc94b3f4a33b29589ULL,0xf8c4efb3b1479939ULL,0x75ee326db1e799dULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=3;
    for(int j=0;j<58;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_i32(B+((j*4)&63));
      x=ap_add_u16(s0,x);
      s1=ap_cmov_ge_i32(s0,s0,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 511, ixb = 8; ap_word s0=1,s1=0;
    for(int j=0;j<29;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,-2); ap_word y=ap_ld_i64(B+((j*8)&63));
      s1=ap_and_u4(x,x);
      x=ap_dot_acc_vu16(x,x,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
