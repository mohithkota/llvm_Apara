#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0x32833106536e95dfULL,0x3170fab23d90fbacULL,0xf08db22fd293056aULL,0x4ad5cfbc1d74bd1cULL,0xf3faa8e879eaa723ULL,0xffec3fee8ed2305dULL,0x3ce1268c9c8052e3ULL,0x8e4edc90253d9e30ULL,0xa93f32a9a1725102ULL,0x9f001680289e32ULL,0x47aa2dbad9e2ec8dULL,0xd5de6e91074206e2ULL,0x7f453a0ef5097b4fULL,0xcadd40e92c34bf1cULL,0x30f47f35d0380cfbULL,0xff6af8af81df6383ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=3;
    for(int j=0;j<(ntrip < 95 ? ntrip : 95);j++){
      ap_word x=ap_ldpi_u16(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      x=ap_sub_i32(y,s1);
      s1=ap_vreduce_add_vi8(x);
      x=ap_nor_u64(x,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 760, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<35;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-2); ap_word y=ap_ld_i64(B+((j*8)&63));
      s1=ap_shl_u4(x,(x)&7);
      s0=ap_vreduce_min_vu32(s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
