#include <apara_c.h>
long long r[8]; int vi=7, hi=40, lo=5, st=2;
int main(void){
  ap_word a=0x123456789abcdef0LL;
  r[0]=ap_addi_i64(a, 7);
  r[1]=ap_slice(a, 40, 5);
  r[2]=ap_set(3, 0xbeef);
  return 0; }
