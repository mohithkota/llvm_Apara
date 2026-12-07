#include <apara_c.h>
long long same, d1, d2;
int main(void){ same=ap_add_i64(3,4);
#if defined(__apara__) || defined(__APARA__)
 d1=111;
#else
 d1=222;
#endif
#ifdef __GNUC__
 d2=1;
#endif
 return 0; }
