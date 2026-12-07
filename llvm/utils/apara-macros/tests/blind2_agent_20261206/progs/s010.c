#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0x7b89296c6dcbac50ULL,0x3cc0f2793fdcab8ULL,0x766bad0734c2da80ULL,0x7dc59a3ad035d259ULL,0x470b9805d2d6b877ULL,0xcf84b683a749f9c5ULL,0x8ceac392904cdefULL,0x7d763fb9854a9657ULL,0x137a977753e8eb43ULL,0xf3d06f863fffc830ULL,0xbedc25e6f3ebcf12ULL,0x5c74e45eff1e5befULL,0x6b9f15c40b680c1cULL,0x238123e5dc338383ULL,0x5ae6a2289a6ab329ULL,0x6bd7f50361b0ee09ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=24;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=3;
    for(int j=0;j<47;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,1); ap_word y=ap_ld_u64(B+((j*8)&63));
      y=ap_cmov_gt_i32(x,x,y);
      y=ap_shr_u32(s0,(s0)&7);
      s0=ap_vmul_vi16(s1,x);
      x=ap_addi_i4(s1,13);
      y=ap_nor_u64(x,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=5;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      s0=ap_shl_u64(s1,(y)&7);
      s1=ap_dot_acc_vu4(s1,x,s0);
      s1=ap_xor_u4(y,y);
      s0=ap_vsub_vi16(x,x);
      y=ap_nor_u16(s1,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 376, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<20;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-2); ap_word y=ap_ld_u8(B+((j*1)&63));
      if((y&1)==0) s0=ap_add_i64(s0,s1); else s0=ap_xor_i64(s0,s1);
      s1=ap_dot_acc_vi8(s1,s1,y);
      x=ap_shr_u32(s1,(x)&7);
      y=ap_sub_u64(s0,x);
      s1=ap_vsub_vu16(s1,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 382, ixb = 8; ap_word s0=1,s1=3;
    for(int j=0;j<32;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,-1); ap_word y=ap_ld_u8(B+((j*1)&63));
      x=ap_cmov_eq_i64(y,s1,x);
      x=ap_vadd_vu16(y,s0);
      y=ap_shr_i16(x,(s0)&7);
      s0=ap_vadd_vi8(s1,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
