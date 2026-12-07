#include <apara_c.h>
unsigned char mem[256]; ap_word R[8];
__attribute__((noinline)) ap_word g(ap_word x){ return ap_add_u64(x,5); }
int main(void){
 for(int i=0;i<32;i++) ap_st_u64(mem+8*i,(ap_word)(i*0x0101010101010101LL));
 ap_u256 q=ap_ld_u256(mem+32); R[0]=g(q[0]); R[1]=q[3]; R[2]=q[1];
 return 0;}
