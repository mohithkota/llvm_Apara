#include <apara_c.h>
long long v1, v2, v3; int k=200;
int main(void){ char c=(char)k; v1=c; unsigned char u=(unsigned char)k; v2=(signed char)u; v3=ap_cast_i8_from_i8((ap_word)k); return 0; }
