#include <apara_c.h>
unsigned char mem[256];
ap_word R1[64],R4[16];
__attribute__((noinline)) ap_u256 f2(ap_u128 a,ap_u128 b,ap_word k,ap_u128 c){ ap_u256 r={ap_add_u64(a[0],k),ap_sub_u64(a[1],b[0]),ap_mul_i16(b[1],c[0]),ap_vadd_vi16(c[1],k)}; return r;}
__attribute__((noinline)) ap_u128 f4(ap_u128 a){ return a; }
__attribute__((noinline)) ap_u256 f5(ap_u256 a){ ap_u256 r={a[3],a[2],a[1],a[0]}; return r; }
int main(void){
 for(int i=0;i<32;i++) ap_st_u64(mem+8*i,(ap_word)(i*0x0101010101010101LL));
 for(int i=0;i<4;i++){ ap_u128 a=ap_ld_u128(mem+16*i),b=ap_ld_u128(mem+16*(i+1)),c=ap_ld_u128(mem+16*(i+2)); ap_u256 s=f2(a,b,i+3,c); for(int j=0;j<4;j++) R1[4*i+j]=s[j]; }
 return 0;}
