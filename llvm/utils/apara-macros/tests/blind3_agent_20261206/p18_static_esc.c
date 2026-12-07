#include <apara_c.h>
static volatile const long long T[4]={1,-1,0x1234567890abcdefLL,3};
ap_word R, R2;
static ap_u256 st;
__attribute__((noinline)) void use(void *p, ap_u256 v){ ap_u256 *q=(ap_u256*)p; *q=v; }
int main(void){ ap_u256 v={T[0],T[1],T[2],T[3]}; use(&st,v); R=ap_pack_64_8(st,v); R2=st[3]; return 0;}
