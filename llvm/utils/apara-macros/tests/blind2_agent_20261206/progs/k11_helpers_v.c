#include <apara_c.h>
static volatile const long long T[16]={0x0102030405060708LL,-1LL,0x7fffffff80000000LL,0x00ff00ff00ff00ffLL,0x1122334455667788LL,-2LL,3LL,0x8000000000000000LL,
 0x0f0f0f0f0f0f0f0fLL,0x123456789abcdef0LL,-100000LL,99999LL,0x0001000200030004LL,0x00ff00ff00ff00ffLL,5LL,6LL};
long long D[16] __attribute__((aligned(32)));
long long r1,r2,r3,r4,r5,r6; ap_u128 V1; ap_u256 V2; long long v1a,v1b,v2a,v2b,v2c,v2d; int n=4;
__attribute__((noinline)) ap_word h_mix(ap_word a, ap_word b){ return ap_add_i64(ap_vmul_vi16(a,b), ap_dot_vi8(a,b)); }
__attribute__((noinline)) ap_u128 h_swap(ap_u128 x){ ap_u128 r={x[1],x[0]}; r[0]=ap_xor_i64(r[0],0x55); return r; }
__attribute__((noinline)) ap_u256 h_rot(ap_u256 x){ ap_u256 r={x[3],x[0],x[1],x[2]}; r[1]=ap_add_i64(r[1],r[2]); return r; }
__attribute__((noinline)) long long h_sum(const long long *p, int k){ ap_word s=0; for(int i=0;i<k;i++) s=ap_add_i64(s,ap_ld_i64(p+i)); return s; }
__attribute__((noinline)) void h_fill(long long *p, ap_word v, int k){ for(int i=0;i<k;i++){ ap_st_i64(p+i, ap_xor_i64(v,i)); } }
__attribute__((noinline)) ap_word h_chain(ap_word a){ return h_mix(h_mix(a,a+1), ap_vadd_vi8(a,a)); }
int main(void){
  for(int i=0;i<16;i++) D[i]=T[i];
  ap_word s=0; for(int i=0;i<n;i++) s=ap_xor_i64(s,h_mix(D[i],D[i+4])); r1=s;
  ap_u128 x=ap_ld_u128(&D[2]); for(int i=0;i<n;i++) x=h_swap(x); V1=x; v1a=x[0]; v1b=x[1];
  ap_u256 y=ap_ld_u256(&D[4]); for(int i=0;i<n+1;i++) y=h_rot(y); V2=y; v2a=y[0];v2b=y[1];v2c=y[2];v2d=y[3];
  r2=h_sum(D,16); r3=h_sum(D+3,9);
  long long buf[8] ; h_fill(buf, D[7], 8); long long t=0; for(int i=0;i<8;i++) t=(long long)((unsigned long long)t+(unsigned long long)buf[i]*(unsigned)(i+1)); r4=t;
  r5=h_chain(D[9]); r6=h_chain(h_chain(D[12]));
  return 0; }
