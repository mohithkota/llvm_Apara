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
/* pack lanes with constants and loop-carried 256 */
ap_word Acc[4], H[2], W;
int main(void){ ap_u256 a=mk256(0);
 for(int i=1;i<20;i++){ ap_u256 b=mk256(i); ap_u256 m={a[1]^b[0],(long long)((unsigned long long)a[2]+(unsigned long long)b[1]),a[3]^b[2],(long long)((unsigned long long)a[0]-(unsigned long long)b[3])}; a=ap_pack_256_64(m); W=ap_pack_64_8(a,b); a[0]^=W; }
 for(int k=0;k<4;k++) Acc[k]=a[k]; ap_u128 h={a[0],a[3]}; ap_u128 hh=ap_pack_128_64(h); H[0]=hh[0]; H[1]=hh[1]; return 0;}
