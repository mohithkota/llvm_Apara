#include <apara_c.h>
static volatile const long long T[4]={1,-1,0x1234567890abcdefLL,3};
ap_word R;
int main(void){ struct { ap_u256 v; } s; ap_u256 v={T[0],T[1],T[2],T[3]}; s.v=v; volatile ap_word *p=(volatile ap_word*)&s; R=p[2]+ap_pack_64_8(s.v,v); return 0;}
