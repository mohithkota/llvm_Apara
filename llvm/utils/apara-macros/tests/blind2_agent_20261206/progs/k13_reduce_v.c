#include <apara_c.h>
#define N 16
static volatile const long long T[N]={0x0102030405060708LL,-1LL,0x7f80ff0001027e81LL,0x8000800080008000LL,0x7fff7fff7fff7fffLL,0x00000000ffffffffLL,0x80000000ffffffffLL,0x123456789abcdef0LL,
 0xf0f0f0f0f0f0f0f0LL,0x0123456789abcdefLL,0x1111111122222222LL,-0x7fffffff00000001LL,0x0f1e2d3c4b5a6978LL,0xdeadbeefcafebabeLL,0x00ff00ff00ff00ffLL,0x0LL};
long long X[N];
long long ra[N][8], rb[N][8], rc[N][8], rd[N][4];
int n=N;
int main(void){
  for(int i=0;i<N;i++) X[i]=T[i];
  for(int i=0;i<n;i++){ ap_word a=X[i];
    ra[i][0]=ap_vreduce_add_vi8(a); ra[i][1]=ap_vreduce_add_vu8(a); ra[i][2]=ap_vreduce_add_vi16(a); ra[i][3]=ap_vreduce_add_vu16(a);
    ra[i][4]=ap_vreduce_add_vi32(a); ra[i][5]=ap_vreduce_add_vu32(a); ra[i][6]=ap_vreduce_add_vi4(a); ra[i][7]=ap_vreduce_add_vu4(a);
    rb[i][0]=ap_vreduce_max_vi8(a); rb[i][1]=ap_vreduce_max_vu8(a); rb[i][2]=ap_vreduce_max_vi16(a); rb[i][3]=ap_vreduce_max_vu16(a);
    rb[i][4]=ap_vreduce_max_vi32(a); rb[i][5]=ap_vreduce_max_vu32(a); rb[i][6]=ap_vreduce_max_vi4(a); rb[i][7]=ap_vreduce_max_vu4(a);
    rc[i][0]=ap_vreduce_min_vi8(a); rc[i][1]=ap_vreduce_min_vu8(a); rc[i][2]=ap_vreduce_min_vi16(a); rc[i][3]=ap_vreduce_min_vu16(a);
    rc[i][4]=ap_vreduce_min_vi32(a); rc[i][5]=ap_vreduce_min_vu32(a); rc[i][6]=ap_vreduce_min_vi4(a); rc[i][7]=ap_vreduce_min_vu4(a);
    rd[i][0]=ap_vreduce_mul_vi32(a); rd[i][1]=ap_vreduce_mul_vu32(a); rd[i][2]=ap_abs_vi8(a); rd[i][3]=ap_abs_vi16(a);
  }
  return 0; }
