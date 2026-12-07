#include <apara_c.h>
unsigned char mem[256];
ap_word R1[32],R4[16];
__attribute__((noinline)) ap_u128 f1(ap_u256 q){ ap_u128 r={ap_add_i32(q[0],q[3]),ap_xor_u64(q[1],q[2])}; return r;}
__attribute__((noinline)) ap_word f3(ap_u128 a,ap_u128 b,ap_u128 c,ap_u128 d,ap_u256 e,ap_u256 f,ap_word g){ return ap_add_u64(ap_add_u64(a[0],b[1]),ap_add_u64(ap_xor_u64(c[1],d[0]),ap_add_u64(e[3],ap_add_u64(f[0],g)))); }
__attribute__((noinline)) ap_u256 f5(ap_u256 a){ ap_u256 r={a[3],a[2],a[1],a[0]}; return r; }
int main(void){
 for(int i=0;i<32;i++) ap_st_u64(mem+8*i,(ap_word)(i*0x0101010101010101LL));
 for(int i=0;i<4;i++){ ap_u256 q=ap_ld_u256(mem+32*i); ap_u128 a=ap_ld_u128(mem+16*i),b=ap_ld_u128(mem+16*(i+1)),c=ap_ld_u128(mem+16*(i+2)); R4[i]=f3(a,b,c,a,q,q,i); }
 return 0;}
