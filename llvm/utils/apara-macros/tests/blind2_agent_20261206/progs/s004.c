#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x1a6916c74da4f9fcULL,0x656412a9b8a1abcdULL,0x27ac435a7a97c643ULL,0x110722311710cf53ULL,0x66ceab360512bd13ULL,0xeaff1a098ca59966ULL,0xccea71ff4a14876aULL,0xc3e1b258fd724452ULL,0x38d048ec0f1099c6ULL,0x8963dc6e8534f457ULL,0x46d4ac7a5c3902b3ULL,0x2c33be0ac79d6793ULL,0x1b2ed40ed3addccbULL,0x36e2f24b43000de0ULL,0xed6f0b09f165c8ceULL,0xd4341aad06905269ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=1;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u8(A,&ixa,1); ap_word y=ap_ld_i64(B+((j*8)&63));
      y=ap_cmov_ge_i64(y,y,y);
      s0=ap_or_u32(s0,x);
      s1=ap_nand_i16(s1,s0);
      x=ap_add_u16(s0,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=3;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u8(A,&ixa,2); ap_word y=ap_ld_u64(B+((j*8)&63));
      s0=ap_xnor_i32(s0,s1);
      y=ap_shr_u64(x,(x)&7);
      s0=ap_cmov_gt_i64(y,x,s0);
      x=ap_vsub_vu32(x,s0);
      s0=ap_cmov_lt_u4(s0,x,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<33;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,2); ap_word y=ap_ld_i16(B+((j*2)&63));
      x=ap_nand_i16(x,s0);
      x=ap_vsub_vi16(s0,s0);
      x=ap_vadd_vi8(y,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
