#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0x7b07fa39c6ab710ULL,0xa754ac3e9f3344d5ULL,0x35c3212dd3b9c9d9ULL,0x41dce77ffa17fea5ULL,0x65aec90a0c68ec55ULL,0xa43e7740604d45f2ULL,0xfd22bb4222527dbdULL,0x7627070a14d138afULL,0xfe55088b01f282cbULL,0xfe1932a285b94cdfULL,0x3e1ffbe3eeb1c97eULL,0x1298deb0069e277dULL,0x28ef45e0fff91e75ULL,0xd786efe5e895dea0ULL,0x997c6b39d0ebe5c2ULL,0xeaded54487e414f8ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 766, ixb = 16; ap_word s0=1,s1=6;
    for(int j=0;j<6;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,-1); ap_word y=ap_ld_i16(B+((j*2)&63));
      s0=ap_cmov_gt_i64(x,s1,s0);
      if((s0&1)==0) y=ap_add_i64(y,x); else y=ap_xor_i64(y,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u16(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      s0=ap_vmul_vi32(s0,s1);
      s1=ap_or_u16(x,s1);
      y=ap_mul_u32(s0,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 760, ixb = 16; ap_word s0=1,s1=8;
    for(int j=0;j<28;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-1); ap_word y=ap_ld_i64(B+((j*8)&63));
      s1=ap_cmov_lt_i64(s1,s0,s1);
      s0=ap_dot_acc_vi4(s0,y,s0);
      x=ap_cmov_le_u32(x,s0,x);
      s1=ap_shl_i16(s1,(x)&7);
      s0=ap_addi_u16(s1,16);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=2;
    for(int j=0;j<17;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,2); ap_word y=ap_ld_i16(B+((j*2)&63));
      y=ap_shr_i64(x,(s1)&7);
      s0=ap_vreduce_add_vu32(x);
      s1=ap_vreduce_max_vi16(x);
      s1=ap_sub_i32(s0,s1);
      s1=ap_sub_i16(x,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
