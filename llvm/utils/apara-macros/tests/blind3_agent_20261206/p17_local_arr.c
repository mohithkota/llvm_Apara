#include <apara_c.h>
static volatile const long long T[4]={1,-1,0x1234567890abcdefLL,3};
ap_word R;
int main(void){ long long a[4] __attribute__((aligned(32))); for(int i=0;i<4;i++) a[i]=T[i]; ap_u256 q=ap_ld_u256(a); R=q[2]+a[1]; return 0;}
