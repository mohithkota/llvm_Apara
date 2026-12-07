#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0x6e20af8e1001a662ULL,0x7423c60d8dbb5b2aULL,0x57eda214921f54d1ULL,0x832f8dd141e6cb06ULL,0x647555ef62f56770ULL,0xa78fe609d956d44ULL,0x6b24f3edcb8a8a87ULL,0x60e9290a89bc446ULL,0x1a3a8beef515f5fbULL,0x4388d4eb00290f12ULL,0xf72fcc47f1517906ULL,0x7b470af1cad08becULL,0x8bf3baebb94eba88ULL,0xeadaf9430256b88bULL,0xe613b789d0d27379ULL,0x914c267250c9b05bULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 760, ixb = 0; ap_word s0=1,s1=5;
    for(int j=0;j<20;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-1); ap_word y=ap_ld_u16(B+((j*2)&63));
      x=ap_dot_acc_vi16(x,y,y);
      s0=ap_sub_i32(s0,s1);
      s1=ap_shl_u8(s0,(y)&7);
      s0=ap_cmov_lt_u32(s0,y,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 760, ixb = 8; ap_word s0=1,s1=9;
    for(int j=0;j<30;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-2); ap_word y=ap_ld_u8(B+((j*1)&63));
      s1=ap_cmov_lt_u32(y,s1,s1);
      x=ap_sub_i64(x,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
