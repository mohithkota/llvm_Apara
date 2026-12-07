#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0xce5b14fe6dd09a35ULL,0x5f3f506ffec20c5fULL,0xd78f14bfeabd3264ULL,0xcbda00f7d1135800ULL,0x930875550d0abfa9ULL,0x8ed26f4705a2f44bULL,0xaa5c477c613eb19ULL,0xe363586f043d9c17ULL,0xd0a7f958be36172fULL,0x5e3d22f245b8ab4dULL,0x12228a2c06a6182bULL,0x701906fea2fd27c4ULL,0xac348ff078b0b7d2ULL,0xd26d09c11cf6c99fULL,0x3e053f1350b67442ULL,0x4e391016e6803d1aULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=61;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=2;
    for(int j=0;j<20;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_i64(B+((j*8)&63));
      x=ap_shr_i8(s0,(x)&7);
      x=ap_shl_u32(y,(y)&7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 510, ixb = 0; ap_word s0=1,s1=2;
    for(int j=0;j<20;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,-2); ap_word y=ap_ld_i16(B+((j*2)&63));
      x=ap_xnor_u16(s1,x);
      x=ap_vreduce_add_vi32(x);
      y=ap_dot_acc_vu32(y,s1,s0);
      s0=ap_add_i32(s0,s0);
      s0=ap_sub_u32(y,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 510, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<10;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,-1); ap_word y=ap_ld_i64(B+((j*8)&63));
      x=ap_dot_acc_vi8(x,y,s0);
      if((s0&1)==0) y=ap_add_i64(y,s1); else y=ap_xor_i64(y,s1);
      s1=ap_vmul_vi8(x,y);
      if((s1&1)==0) s1=ap_add_i64(s1,y); else s1=ap_xor_i64(s1,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
