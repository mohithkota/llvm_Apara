#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0x1cc62be5783646bfULL,0x6490fd4ac393fd0eULL,0xaf11bab1240f16a7ULL,0x23813fa90b13a023ULL,0x1cc919f6f344bafbULL,0x3b5766388903a9c8ULL,0xc1f194dbb6258a84ULL,0x25bc160423bc4710ULL,0xbd9b945efb51a509ULL,0xa983c108087a442cULL,0x22f6cf670f849d97ULL,0x892120dd3b2de7deULL,0x729fce14bb7cd907ULL,0x699e317f86ac7bc5ULL,0xff106140347639e0ULL,0x17d625f897d42fdfULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=48;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=3;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      y=ap_vsub_vi16(x,x);
      x=ap_xnor_u16(s1,x);
      s1=ap_cmov_ne_u4(y,y,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=5;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_i64(A,&ixa,1); ap_word y=ap_ld_u64(B+((j*8)&63));
      y=ap_shr_i8(x,(s0)&7);
      x=ap_nor_i64(x,s0);
      s1=ap_shl_u4(y,(x)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
