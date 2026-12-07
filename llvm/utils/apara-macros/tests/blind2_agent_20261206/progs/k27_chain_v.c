#include <apara_c.h>
static volatile const long long T[8]={0x0123456789abcdefLL,0x1,-1,0x7ff,0xdeadbeefLL,0x8000,0x55aa55aa55aa55aaLL,12345};
long long X[8],Y[8]; int n=8;
int main(void){
  for(int i=0;i<8;i++) X[i]=T[i];
  for(int i=0;i<n;i++){ ap_word a=X[i];
    a=ap_add_i32(a,0x11); a=ap_mul_i16(a,3); a=ap_shl_i64(a,7); a=ap_xor_u8(a,0x5a); a=ap_vadd_vi16(a,a); a=ap_vmul_vu8(a,a);
    a=ap_nor_i64(a,ap_slice(a,40,8)); a=ap_shr_i64(a,3); a=ap_sub_u32(a,ap_dot_vi8(a,a)); a=ap_cmov_ne_i8(a,a,ap_abs_vi16(a));
    a=ap_vreduce_add_vi16(a); a=ap_cast_i16_from_i64(a); a=ap_div_i32(a, 7); a=ap_dot_acc_vu16(a,a,0x0001000200030004LL);
    Y[i]=a; }
  return 0; }
