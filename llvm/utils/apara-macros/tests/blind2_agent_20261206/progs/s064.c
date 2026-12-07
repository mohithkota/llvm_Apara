#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0xa15609271ff63c01ULL,0x6769fc6f9cecdeeeULL,0xeb86b18089419f93ULL,0x4506350afd60b62ULL,0xfcd40b9d34194e29ULL,0xb440d80f44c6267aULL,0xcdd29d96e9a60be9ULL,0xcd985768a1eedf23ULL,0x338ccb9cc3b82493ULL,0xd1c5554eb2db3722ULL,0xa728f840c73791d7ULL,0x25be0914f9997523ULL,0xdc80372e146e902cULL,0x70a6383e6aaf1061ULL,0xb8a65eba32c129e6ULL,0x156b2102064cdc2dULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=8;
    for(int j=0;j<(ntrip < 99 ? ntrip : 99);j++){
      ap_word x=ap_ldpi_i8(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      s1=ap_and_i64(x,s1);
      s0=ap_vreduce_min_vu8(s1);
      x=ap_cmov_gt_u16(y,x,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=1;
    for(int j=0;j<(ntrip < 49 ? ntrip : 49);j++){
      ap_word x=ap_ldpi_i64(A,&ixa,2); ap_word y=ap_ld_i8(B+((j*1)&63));
      y=ap_or_u8(y,y);
      y=ap_shr_i16(s0,(s0)&7);
      y=ap_addi_i4(s0,-36);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=0;
    for(int j=0;j<37;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,2); ap_word y=ap_ld_i32(B+((j*4)&63));
      s0=ap_mul_i8(x,x);
      s1=ap_dot_acc_vu16(s1,s0,y);
      x=ap_vmul_vi8(s0,s1);
      y=ap_shl_u16(y,(s1)&7);
      s0=ap_or_i64(s1,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=1;
    for(int j=0;j<(ntrip < 99 ? ntrip : 99);j++){
      ap_word x=ap_ldpi_u16(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      x=ap_dot_acc_vu16(x,x,x);
      y=ap_vsub_vi32(s1,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
