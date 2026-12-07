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
__attribute__((noinline)) ap_u128 h128(ap_u128 q){ return ap_pack_128_64(q); }
__attribute__((noinline)) ap_u256 h256(ap_u256 q){ ap_u256 r=ap_pack_256_64(q); return r; }
__attribute__((noinline)) ap_word h64(ap_u256 a, ap_u256 b){ return ap_pack_64_8(a,b); }
__attribute__((noinline)) ap_u256 hmix(ap_u128 a, ap_u128 b){ ap_u256 r={a[0],a[1],b[0],b[1]}; return ap_pack_256_64(r); }
ap_word A[16], Bv[32], C[8], D[32];
int main(void){ for(int i=0;i<8;i++){ ap_u128 a=h128(mk128(i*3)); ap_u256 b=h256(mk256(i*5)); C[i]=h64(mk256(i),b); ap_u256 d=hmix(a,mk128(i)); A[2*i]=a[0];A[2*i+1]=a[1]; for(int k=0;k<4;k++){Bv[4*i+k]=b[k]; D[4*i+k]=d[k];} } return 0;}
