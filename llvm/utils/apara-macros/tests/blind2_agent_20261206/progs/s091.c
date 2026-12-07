#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0x2c20b8f797323b35ULL,0xaf0e4600f7ae9466ULL,0x294ede10adb3f6a0ULL,0xf2ff5cd566f9ddcfULL,0xd825e197757fc9f0ULL,0xbe0bbbcdc83ef048ULL,0x7727722570ab92efULL,0xd3b6afae754452afULL,0x3e615900416c0f13ULL,0x9a7192b03019f95cULL,0x5eddb821d71f950fULL,0x7d8d0a8accd6e862ULL,0xf6c53ad637bea563ULL,0x3775a775ca9fcc15ULL,0xc137955662f0c11dULL,0xc43169f71739751bULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=48;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 376, ixb = 24; ap_word s0=1,s1=8;
    for(int j=0;j<22;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s0=ap_xnor_i32(y,s1);
      s1=ap_shr_i16(x,(x)&7);
      s1=ap_dot_acc_vu4(s1,x,s1);
      s1=ap_dot_acc_vu8(s1,s0,y);
      s1=ap_vsub_vi8(y,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<40;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      x=ap_addi_u64(s0,3);
      s0=ap_xor_i8(s0,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 376, ixb = 8; ap_word s0=1,s1=6;
    for(int j=0;j<21;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-2); ap_word y=ap_ld_i64(B+((j*8)&63));
      y=ap_addi_i4(s0,-31);
      x=ap_nand_u8(s1,y);
      s1=ap_xnor_u8(s1,s0);
      y=ap_add_u64(y,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=7;
    for(int j=0;j<17;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      y=ap_sub_i8(s0,x);
      s0=ap_dot_acc_vi4(s0,y,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
