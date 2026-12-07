#include <apara_c.h>
unsigned char mem[256]; ap_word R[8];
__attribute__((noinline)) ap_word g(ap_u256 q){ return ap_add_u64(q[0],q[3]); }
int main(void){
 for(int i=0;i<32;i++) ap_st_u64(mem+8*i,(ap_word)(i*0x0101010101010101LL));
 for(int i=0;i<4;i++){ ap_u256 q=ap_ld_u256(mem+32*i); R[i]=g(q); }
 return 0;}
