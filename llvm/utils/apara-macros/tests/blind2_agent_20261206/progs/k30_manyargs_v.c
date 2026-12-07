#include <apara_c.h>
long long r1,r2,r3; ap_u128 R4; ap_u256 R5;
static volatile const long long T[12]={11,-22,33,-44,55,-66,77,-88,99,-110,121,-132};
long long G[12];
__attribute__((noinline)) ap_word many(ap_word a,ap_word b,ap_word c,ap_word d,ap_word e,ap_word f,ap_word g,ap_word h,ap_word i,ap_word j,ap_word k,ap_word l){
  ap_word s=ap_add_i64(a,b); s=ap_mul_i32(s,c); s=ap_xor_i64(s,d); s=ap_sub_i16(s,e); s=ap_add_i64(s,ap_dot_vi16(f,g)); s=ap_cmov_gt_i32(h,s,i); s=ap_vadd_vi8(s,j); s=ap_add_i64(s,ap_shl_i64(k,3)); return ap_xor_i64(s,l); }
__attribute__((noinline)) ap_u256 wide(ap_u256 a, ap_u256 b, ap_u128 c){ ap_u256 r; r[0]=ap_add_i64(a[0],b[3]); r[1]=ap_add_i64(a[1],c[0]); r[2]=ap_xor_i64(a[2],c[1]); r[3]=ap_mul_i64(a[3],b[0]); return r; }
__attribute__((noinline)) ap_u128 mid(ap_u128 a, ap_u128 b, ap_word s){ ap_u128 r={ap_add_i64(a[0],s), ap_sub_i64(b[1],s)}; return r; }
int main(void){
  for(int i=0;i<12;i++) G[i]=T[i];
  r1=many(G[0],G[1],G[2],G[3],G[4],G[5],G[6],G[7],G[8],G[9],G[10],G[11]);
  r2=many(r1,G[1],G[2],r1,G[4],r1,G[6],G[7],-1,G[9],r1,G[11]);
  ap_u256 a={G[0],G[1],G[2],G[3]}, b={G[4],G[5],G[6],G[7]}; ap_u128 c={G[8],G[9]};
  R5=wide(a,b,c); R5=wide(R5,a,mid(c,c,r1)); R4=mid(c,mid(c,c,5),r2); r3=R4[0]^R5[3];
  return 0; }
