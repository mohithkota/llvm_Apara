#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0x8aba63ed64d94a35ULL,0xb54807bfe60922caULL,0xf5668744dce6e87dULL,0x5e7bf0986bb92d99ULL,0x886507b35d79baf5ULL,0x5fedcced66baa786ULL,0x8cd2b805065de18cULL,0xd76d3226c2fc2ad0ULL,0xfe288cbdf39f1708ULL,0xedb4d8bf62218d21ULL,0xf034fd3038538db5ULL,0xdec7c139e368d31ULL,0x3dc5e12863a0b4deULL,0xf22e2c392b64f280ULL,0x90182bbb8789866bULL,0x250dc0de03d7142eULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=4;
    for(int j=0;j<(ntrip < 95 ? ntrip : 95);j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_i32(B+((j*4)&63));
      x=ap_shl_i16(s0,(x)&7);
      x=ap_dot_acc_vu8(x,s0,s0);
      s1=ap_vmul_vi32(x,y);
      y=ap_dot_acc_vu4(y,x,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<10;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      s1=ap_add_u32(s0,s0);
      y=ap_shr_u8(s0,(s1)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 760, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<46;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-1); ap_word y=ap_ld_u32(B+((j*4)&63));
      s0=ap_shr_i32(s0,(s0)&7);
      s1=ap_dot_acc_vu4(s1,y,s0);
      s0=ap_nor_u8(x,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=5;
    for(int j=0;j<38;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      y=ap_shl_i8(y,(y)&7);
      s1=ap_addi_i16(s0,-36);
      x=ap_shl_i64(x,(y)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
