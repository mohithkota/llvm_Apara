#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x7476189975a3adb3ULL,0xc5521660f3a3c571ULL,0xb49c83dc2cbc408cULL,0xbb61a9cd649dda6eULL,0x6efacd5b59885afcULL,0xccce240c81c1e7ffULL,0x886c3a301c26ffa8ULL,0x1484f4071f0e4b4aULL,0x74b8de87bc991c53ULL,0xc425b3f436f40f2ULL,0xeed69fbba8a82a07ULL,0xf273b44ca5c2948bULL,0x55d98c6e3459294eULL,0x4f353a133acdf616ULL,0xc49cd65bd6c2703cULL,0x3430cb17fcc1b543ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=61;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=6;
    for(int j=0;j<31;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,2); ap_word y=ap_ld_u16(B+((j*2)&63));
      if((x&1)==0) x=ap_add_i64(x,y); else x=ap_xor_i64(x,y);
      y=ap_cmov_gt_i4(y,y,y);
      s1=ap_shl_u64(y,(s1)&7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 511, ixb = 16; ap_word s0=1,s1=8;
    for(int j=0;j<54;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-2); ap_word y=ap_ld_i64(B+((j*8)&63));
      s1=ap_dot_acc_vi4(s1,s0,s1);
      s0=ap_addi_i32(s0,40);
      y=ap_vreduce_add_vu8(s1);
      x=ap_and_i64(s0,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
