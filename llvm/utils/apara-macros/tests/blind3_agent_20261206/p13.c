#include <apara_c.h>
static volatile const long long T[32] = {
 0x0123456789abcdefLL, -1LL, 0LL, 0x5555555555555555LL, (long long)0xaaaaaaaaaaaaaaaaULL, (long long)0xff00ff00ff00ff00ULL,
 0x00ff00ff00ff00ffLL, (long long)0x8000000000000000LL, 0x7fffffffffffffffLL, (long long)0xdeadbeefcafebabeULL,
 0x80LL, 0xffLL, 0x100LL, 0x1ffLL, (long long)0xffffffffffffff80LL, 0x0102030405060708LL,
 (long long)0xf0f0f0f0f0f0f0f0ULL, 0x0f0f0f0f0f0f0f0fLL, 1LL, (long long)0x8081828384858687ULL,
 (long long)0xfedcba9876543210ULL, 0x7f7f7f7f7f7f7f7fLL, (long long)0x8080808080808080ULL, 0x00000000ffffffffLL,
 (long long)0xffffffff00000000ULL, 0x1234LL, (long long)0xffffffffffff0000LL, 0x00ff000000000000LL,
 0xabLL, 0xcdLL, (long long)0xef00000000000001LL, 0x4000000000000000LL};
static ap_u256 mk256(int s){ ap_u256 r={T[s&31],T[(s+7)&31],T[(s+13)&31],T[(s+19)&31]}; return r;}
static ap_u128 mk128(int s){ ap_u128 r={T[s&31],T[(s+5)&31]}; return r;}
/* signed char/short arrays aligned 4 inside struct */
struct W { unsigned char b[16]; unsigned short s[8]; unsigned int i[4]; } ;
static struct W w __attribute__((aligned(8)));
ap_word RB[4], RS[4], RI[4];
int main(void){ for(int i=0;i<16;i++) w.b[i]=(unsigned char)(0x80+T[i]); for(int i=0;i<8;i++) w.s[i]=(unsigned short)(T[i+4]); for(int i=0;i<4;i++) w.i[i]=(unsigned)T[i+9];
 for(int i=0;i<4;i++){ RB[i]=ap_ld_be32(&w.b[4*i]); RS[i]=ap_ld_be32(&w.s[2*i]); RI[i]=ap_ld_be32(&w.i[i]); } return 0;}
