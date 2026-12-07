#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0xc12776e46dd451b2ULL,0x1a004483b96ba5cbULL,0x5dcc39d710f48bb9ULL,0x769dd09fb2a724d8ULL,0xb2eaa635ffb86c8ULL,0xaa3fc17d9ba845e4ULL,0x97323aed2b8b1a47ULL,0x53fa573e58358c1bULL,0xb5c973c54457b530ULL,0x9f40aa425458b675ULL,0x4ecfd2bdba023ff2ULL,0xfd8b29067919d906ULL,0xc38d9a77f6798776ULL,0x6696e05995351857ULL,0xeefd282a3929bb9aULL,0x15993b809ce04f5aULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 796, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<20;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-2); ap_word y=ap_ld_u32(B+((j*4)&63));
      x=ap_mul_u16(x,s0);
      y=ap_xor_u16(s1,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=1;
    for(int j=0;j<(ntrip < 49 ? ntrip : 49);j++){
      ap_word x=ap_ldpi_u64(A,&ixa,2); ap_word y=ap_ld_u8(B+((j*1)&63));
      x=ap_dot_acc_vi16(x,y,s0);
      if((s1&1)==0) s0=ap_add_i64(s0,y); else s0=ap_xor_i64(s0,y);
      x=ap_addi_i32(x,-2);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=6;
    for(int j=0;j<7;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      x=ap_shr_i64(s0,(y)&7);
      s1=ap_cmov_ne_u32(x,x,s1);
      s0=ap_cmov_gt_u8(y,s0,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
