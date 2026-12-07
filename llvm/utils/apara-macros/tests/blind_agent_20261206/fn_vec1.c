#include <apara_c.h>
static const unsigned long long cA[16]={0x8000000000000081ULL,0xffffffffffffffffULL,0x0123456789abcdefULL,3,1,0x7fffffffffffffffULL,0xdeadbeefcafebabeULL,0x00000000ffffffffULL,0xffffffff00000000ULL,0x8000000080000000ULL,0x1234,0xf0f0f0f0f0f0f0f0ULL,7,9,0x4000000000000000ULL,0x55aa55aa55aa55aaULL};
unsigned char mem[256];
ap_word R1[32],R2[32],R3[64],R4[16];
__attribute__((noinline)) ap_u128 f1(ap_u256 q){ ap_u128 r={ap_add_i32(q[0],q[3]),ap_xor_u64(q[1],q[2])}; return r;}
__attribute__((noinline)) ap_u256 f2(ap_u128 a,ap_u128 b,ap_word k,ap_u128 c){ ap_u256 r={ap_add_u64(a[0],k),ap_sub_u64(a[1],b[0]),ap_mul_i16(b[1],c[0]),ap_vadd_vi16(c[1],k)}; return r;}
__attribute__((noinline)) ap_word f3(ap_u128 a,ap_u128 b,ap_u128 c,ap_u128 d,ap_u256 e,ap_u256 f,ap_word g){ return ap_add_u64(ap_add_u64(a[0],b[1]),ap_add_u64(ap_xor_u64(c[1],d[0]),ap_add_u64(e[3],ap_add_u64(f[0],g)))); }
__attribute__((noinline)) ap_u128 f4(ap_u128 a){ return a; }
__attribute__((noinline)) ap_u256 f5(ap_u256 a){ ap_u256 r={a[3],a[2],a[1],a[0]}; return r; }
int main(void){
 for(int i=0;i<32;i++) ap_st_u64(mem+8*i,(ap_word)cA[i%16]);
 for(int i=0;i<4;i++){
  ap_u256 q=ap_ld_u256(mem+32*i); ap_u128 r=f1(q); R1[2*i]=r[0];R1[2*i+1]=r[1];
  ap_u128 a=ap_ld_u128(mem+16*i),b=ap_ld_u128(mem+16*(i+1)),c=ap_ld_u128(mem+16*(i+2));
  ap_u256 s=f2(a,b,(ap_word)cA[i+3],c); for(int j=0;j<4;j++) R3[4*i+j]=s[j];
  R4[i]=f3(a,b,c,f4(a),q,f5(q),i);
  ap_u128 t=f4(f4(r)); R2[2*i]=t[0];R2[2*i+1]=t[1];
  ap_u256 u=f5(f5(f5(q))); for(int j=0;j<4;j++) R3[32+4*i+j]=u[j];
 }
 return 0;}
