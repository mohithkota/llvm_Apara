#include <apara_c.h>
static volatile const unsigned long long T[8]={0x0123456789abcdefULL,0xfedcba9876543210ULL,0xdeadbeefcafef00dULL,0xffffffff00000000ULL,0x00000000ffffffffULL,0x8000000000000001ULL,0x5555aaaa5555aaaaULL,0x0ULL};
long long R1[8],R2[8],R3[8],R4[8],R5[8]; long long P16, P32; ap_u128 P128; ap_u256 Q; long long Q0,Q1,Q2,Q3,P0,P1; int nv=8;
unsigned long long V[8];
int main(void){
  for(int i=0;i<8;i++) V[i]=T[i];
  for(int i=0;i<nv;i++){ ap_word x=(ap_word)V[i];
    R1[i]=ap_slice(x,47,16); R2[i]=ap_slice(x,63,60); R3[i]=ap_slice(x,31,0)|ap_set(2, 0xbeef)|ap_set(5,77);
    ap_word hi=ap_slice(x,63,32), lo=ap_slice(x,31,0);
    R4[i]=ap_pack_64_32(lo,hi);
    R5[i]=(long long)(((V[i]>>16)&0xffffffffffffULL)); }
  ap_u256 q={(ap_word)V[0],(ap_word)V[1],(ap_word)V[2],(ap_word)V[3]};
  P16=ap_pack_64_16(q); P32=ap_pack_64_32(V[2],V[5]);
  P128=ap_pack_128_32(q); P0=P128[0]; P1=P128[1];
  Q=q; Q0=Q[0];Q1=Q[1];Q2=Q[2];Q3=Q[3];
  return 0; }
