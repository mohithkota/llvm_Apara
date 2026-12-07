#include <apara_c.h>
long long X[4]; long long addr, same1, same2;
int main(void){ X[0]=5; addr=(long long)(unsigned long)&X[0]; same1=ap_add_i64(X[0],7); same2=X[0]+7; return 0; }
