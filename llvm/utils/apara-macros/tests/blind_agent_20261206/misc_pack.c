#include <apara_c.h>
static const unsigned long long cA[12]={0x8000000000000081ULL,0xffffffffffffffffULL,0x0123456789abcdefULL,0,1,0x7fffffffffffffffULL,0xdeadbeefcafebabeULL,0x00000000ffffffffULL,0xffffffff00000000ULL,0x8000000080000000ULL,0x1234,0xf0f0f0f0f0f0f0f0ULL};
ap_word A[12];
ap_word S0[12],S1[12],S2[12],S3[12],S4[12],S5[12],S6[12],S7[12],S8[12];
ap_word P32[12],P16[12],P128[24],SET[8],SET2[8];
int main(void){
 for(int i=0;i<12;i++)A[i]=(ap_word)cA[i];
 for(int i=0;i<12;i++){ ap_word x=A[i];
  S0[i]=ap_slice(x,7,0); S1[i]=ap_slice(x,15,8); S2[i]=ap_slice(x,31,16); S3[i]=ap_slice(x,63,32); S4[i]=ap_slice(x,63,0);
  S5[i]=ap_slice(x,40,13); S6[i]=ap_slice(x,0,0); S7[i]=ap_slice(x,63,63); S8[i]=ap_slice(x,62,1);
  P32[i]=ap_pack_64_32(x,A[(i+5)%12]);
  ap_u256 q={x,A[(i+1)%12],A[(i+2)%12],A[(i+3)%12]};
  P16[i]=ap_pack_64_16(q);
  ap_u128 r=ap_pack_128_32(q); P128[2*i]=r[0]; P128[2*i+1]=r[1];
 }
 SET[0]=ap_set(0,0x1234); SET[1]=ap_set(1,0xffff); SET[2]=ap_set(2,0x8001); SET[3]=ap_set(3,0x7fff);
 SET[4]=ap_set(4,1); SET[5]=ap_set(5,0xabcd); SET[6]=ap_set(6,0xffff); SET[7]=ap_set(7,0xff);
 SET2[0]=ap_set(0,0)|ap_set(2,0x55aa); SET2[1]=ap_set(1,0x0f0f)^ap_set(3,0xf0f0);
 return 0;}
