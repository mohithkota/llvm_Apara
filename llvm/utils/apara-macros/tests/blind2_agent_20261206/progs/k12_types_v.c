#include <apara_c.h>
#define MK(T) ap_word T##_a, T##_b, T##_c, T##_d, T##_e, T##_f, T##_g, T##_h, T##_i, T##_j, T##_k;
MK(i4) MK(i8) MK(i16) MK(i32) MK(i64) MK(u4) MK(u8) MK(u16) MK(u32) MK(u64)
static volatile const long long IN[8]={0x7f,0x80,-1,0x1234,0xfedc,0x7fffffff,0x80000000LL,-0x12345678abcdLL};
long long X[8]; int sh=3; int idx=0;
#define BODY(T) { ap_word a=X[idx], b=X[idx+1]; b = b==0?1:b; \
  T##_a=ap_add_##T(a,b); T##_b=ap_sub_##T(a,b); T##_c=ap_mul_##T(a,b); T##_d=ap_and_##T(a,b); T##_e=ap_or_##T(a,b); \
  T##_f=ap_xor_##T(a,b); T##_g=ap_nor_##T(a,b); T##_h=ap_nand_##T(a,b); T##_i=ap_xnor_##T(a,b); \
  T##_j=ap_shl_##T(a,sh); T##_k=ap_shr_##T(a,sh); }
int main(void){
  for(int i=0;i<8;i++) X[i]=IN[i];
  BODY(i4) BODY(i8) BODY(i16) BODY(i32) BODY(i64) BODY(u4) BODY(u8) BODY(u16) BODY(u32) BODY(u64)
  return 0; }
