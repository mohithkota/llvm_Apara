#include <apara_c.h>
ap_u128 V[8] __attribute__((aligned(16))); ap_u256 Q[4] __attribute__((aligned(32)));
static volatile const long long T[32]={1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,0x1111,0x2222,0x3333,0x4444,0x5555,0x6666,0x7777,0x8888,-1,-2,-3,-4,-5,-6,-7,-8};
long long O[16]; ap_u128 R1; ap_u256 R2; int k=3, m=5;
int main(void){
  for(int i=0;i<8;i++){ V[i][0]=T[2*i]; V[i][1]=T[2*i+1]; }
  for(int i=0;i<4;i++){ Q[i][0]=T[4*i+16]; Q[i][1]=T[4*i+17]; Q[i][2]=T[4*i+18]; Q[i][3]=T[4*i+19]; }
  ap_u128 acc=ap_ld_u128(&V[0]);
  for(int i=1;i<8;i++){ ap_u128 x=ap_ld_u128(&V[(i*k)&7]); acc[i&1]=ap_add_i64(acc[i&1], x[(i+1)&1]); acc[(i+1)&1]=ap_xor_i64(acc[(i+1)&1], x[i&1]); }
  R1=acc;
  ap_u256 q=ap_ld_u256(&Q[m&3]);
  for(int i=0;i<k+2;i++){ ap_u256 r=ap_ld_u256(&Q[i&3]); q[i&3]=ap_vadd_vi16(q[i&3], r[(i+1)&3]); q[(i+2)&3]=ap_mul_i64(q[(i+2)&3], r[i&3]|1); }
  R2=q;
  ap_u128 s=V[1]+V[2]; ap_u128 d=V[3]*V[4]; O[0]=s[0]; O[1]=s[1]; O[2]=d[0]; O[3]=d[1];
  ap_st_u128(&V[7], s); ap_st_u256(&Q[1], q); O[4]=V[7][0]^V[7][1]; O[5]=Q[1][2]; O[6]=Q[1][3];
  return 0; }
