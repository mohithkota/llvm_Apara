#include <apara_c.h>
#define N 40
static volatile const unsigned char T[16]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
unsigned char op[N]; long long a[N]; long long res[N]; long long fin; int n=N;
int main(void){
  for(int i=0;i<N;i++){ op[i]=T[(i*7+3)&15]; a[i]=(long long)i*0x0101010101LL-77; }
  ap_word acc=1;
  for(int i=0;i<n;i++){ ap_word x=a[i];
    switch(op[i]&7){ case 0: acc=ap_add_i64(acc,x); break; case 1: acc=ap_xor_u32(acc,x); break; case 2: acc=ap_vadd_vi16(acc,x); break;
      case 3: acc=ap_dot_acc_vi8(acc,x,acc); break; case 4: acc=ap_cmov_lt_i64(x,acc,ap_shl_i64(acc,1)); break;
      case 5: acc=ap_slice(acc,50,3)+ap_mul_i16(x,3); break; case 6: acc=ap_nor_i32(acc,x); break; default: acc=ap_vreduce_max_vi8(acc^x); }
    res[i]=acc; }
  fin=acc;
  return 0; }
