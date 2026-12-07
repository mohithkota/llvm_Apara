#include <apara_c.h>
unsigned char mem[256]; ap_word R1[64];
__attribute__((noinline)) ap_u128 f1(ap_u256 q){ ap_u128 r={ap_add_i32(q[0],q[3]),ap_xor_u64(q[1],q[2])}; return r;}
int main(void){
 for(int i=0;i<32;i++) ap_st_u64(mem+8*i,(ap_word)(i*0x0101010101010101LL));
 for(int i=0;i<4;i++){
  ap_u256 q=ap_ld_u256(mem+32*i); ap_u128 r=f1(q); R1[2*i]=r[0];R1[2*i+1]=r[1];
  ap_u128 a=ap_ld_u128(mem+16*i); R1[16+i]=a[0]+a[1];
 }
 return 0;}
