#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0x69ca47e7582600e9ULL,0x1c4a09caeeee3183ULL,0xc08a607352d09515ULL,0x82e394bd8dea3aa4ULL,0xcb76f5acec81292ULL,0xb7880d7ae0b6517ULL,0xbc66323ac2232d71ULL,0x2783770446a32f42ULL,0xbbd6b49e746f25d4ULL,0xa164c2670b9f15ecULL,0x811870038bcd1acbULL,0xdb15976c381b78feULL,0x9a4130c7e437eaf0ULL,0x92c780ae49346aabULL,0x666b98e85f0635a0ULL,0x3fadcd4e07cca836ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 382, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<25;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,-1); ap_word y=ap_ld_u32(B+((j*4)&63));
      s0=ap_cmov_le_u32(y,x,s0);
      s0=ap_or_u64(s1,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 376, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<13;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-1); ap_word y=ap_ld_u64(B+((j*8)&63));
      x=ap_add_u4(x,s0);
      s0=ap_cmov_eq_u16(x,s1,s0);
      s1=ap_mul_i64(s1,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
