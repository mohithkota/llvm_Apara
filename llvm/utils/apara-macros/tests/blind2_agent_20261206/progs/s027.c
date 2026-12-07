#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x46f7c9eab38cf45aULL,0x4935b675f5010841ULL,0x12ee52d232477961ULL,0x4120ac1510bc09c5ULL,0x8a20d9bfd30288e7ULL,0x40bee3855543db2bULL,0xd58af9595f53f301ULL,0x672490e5d09b0bf1ULL,0x3f725d532eef070eULL,0x3d657b91e8e0e237ULL,0xd24375777dbd48a3ULL,0xbad02341124327d2ULL,0xa3377235eaf5c04fULL,0xa77bf53192b007daULL,0x9c5d1edb1427c9d4ULL,0x6cdac39dd6ad2467ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=2;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_i8(A,&ixa,2); ap_word y=ap_ld_u64(B+((j*8)&63));
      x=ap_cmov_ge_i64(y,y,x);
      y=ap_shr_i16(x,(x)&7);
      x=ap_nand_i16(x,y);
      s0=ap_nand_u16(s1,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=2;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u16(A,&ixa,2); ap_word y=ap_ld_i32(B+((j*4)&63));
      s0=ap_vreduce_max_vi4(s1);
      s0=ap_vmul_vu32(x,s0);
      s1=ap_cmov_lt_u32(s0,s1,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<35;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      x=ap_vadd_vu16(y,s0);
      y=ap_vsub_vu32(s1,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 792, ixb = 24; ap_word s0=1,s1=1;
    for(int j=0;j<17;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-1); ap_word y=ap_ld_i64(B+((j*8)&63));
      x=ap_shl_i64(x,(y)&7);
      x=ap_and_u64(s1,s1);
      s1=ap_vadd_vi32(s0,x);
      s0=ap_dot_acc_vi32(s0,y,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
