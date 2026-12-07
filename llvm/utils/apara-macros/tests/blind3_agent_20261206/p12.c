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
/* ld_be32 data from big table, tiny loops, dirty high bytes */
static volatile const unsigned int TI[24]={0xffffffffu,0,0x80000000u,0x7fffffffu,0x01020304u,0xdeadbeefu,0xaaaaaaaau,0x55555555u,1,0xff,0xff00,0xff0000,0xff000000u,0x80808080u,0x7f7f7f7fu,0x12345678u,0xfedcba98u,0xf0f0f0f0u,0x0f0f0f0fu,0xcafebabeu,2,3,4,5};
static unsigned int I[24] __attribute__((aligned(8)));
ap_word R[24]; ap_word X;
int main(void){ for(int i=0;i<24;i++) I[i]=TI[i]; X=0;
 for(int i=0;i<24;i++){ R[i]=ap_ld_be32(I+i); X=ap_pack_64_8(mk256(R[i]&31), mk256((R[i]>>8)&31)) ^ X; } return 0;}
