#include <apara_c.h>
#define N 24
static volatile const long long T[N]={0x0102030405060708LL,-1LL,0x7f80ff0001027e81LL,0x8000800080008000LL,0x7fff7fff7fff7fffLL,0x00000000ffffffffLL,0x80000000ffffffffLL,0x123456789abcdef0LL,
 0xf0f0f0f0f0f0f0f0LL,0x0123456789abcdefLL,0x1111111122222222LL,-0x7fffffff00000001LL,0x0f1e2d3c4b5a6978LL,0xdeadbeefcafebabeLL,0x00ff00ff00ff00ffLL,0x0LL,
 0x4444444444444444LL,0x9999999999999999LL,0x7777777777777777LL,0x1,0x2,0x3,0x4,0x5};
long long X[N]; long long r[8][2]; int n=N;
int main(void){
  for(int i=0;i<N;i++) X[i]=T[i];
  ap_word a0=0,a1=0,a2=0,a3=0,a4=0,a5=0,a6=0,a7=0, d0=0;
  for(int i=0;i<n-1;i++){ ap_word x=X[i], y=X[i+1];
    a0=ap_dot_acc_vi4(a0,x,y); a1=ap_dot_acc_vu4(a1,x,y); a2=ap_dot_acc_vi8(a2,x,y); a3=ap_dot_acc_vu8(a3,x,y);
    a4=ap_dot_acc_vi16(a4,x,y); a5=ap_dot_acc_vu16(a5,x,y); a6=ap_dot_acc_vi32(a6,x,y); a7=ap_dot_acc_vu32(a7,x,y);
    d0=ap_add_i64(d0, ap_dot_vi8(x,y)); }
  r[0][0]=a0;r[1][0]=a1;r[2][0]=a2;r[3][0]=a3;r[4][0]=a4;r[5][0]=a5;r[6][0]=a6;r[7][0]=a7; r[0][1]=d0;
  return 0; }
