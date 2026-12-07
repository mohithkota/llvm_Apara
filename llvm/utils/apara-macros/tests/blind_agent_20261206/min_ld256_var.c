#include <apara_c.h>
unsigned char mem[256]; ap_word R[8];
int main(void){
 for(int i=0;i<32;i++) ap_st_u64(mem+8*i,(ap_word)(i*0x0101010101010101LL));
 for(int i=0;i<2;i++){ ap_u256 q=ap_ld_u256(mem+32*i); R[4*i]=q[0];R[4*i+1]=q[3]; }
 return 0;}
