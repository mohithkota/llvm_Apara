#include <apara_c.h>
#define N 8
static volatile const long long T[N]={0x0102030405060708LL,-1LL,0x7f80ff0001027e81LL,0x8000800080008000LL,0x7fff7fff7fff7fffLL,0x80000000ffffffffLL,0xdeadbeefcafebabeLL,0x00ff00ff00ff00ffLL};
long long X[N]; long long W1[N][2],W2[N][2],W3[N][2],W4[N][2],W5[N][2],W6[N][2]; long long Nn1[N],Nn2[N],Nn3[N],Nn4[N],Nn5[N],S1[N],S2[N],S3[N]; int n=N;
int main(void){
  for(int i=0;i<N;i++) X[i]=T[i];
  for(int i=0;i<n;i++){ ap_word a=X[i], b=X[(i+3)%N];
    ap_u128 w;
    w=ap_vcast_vi16_from_vi8(a); W1[i][0]=w[0]; W1[i][1]=w[1];
    w=ap_vcast_vi16_from_vu8(a); W2[i][0]=w[0]; W2[i][1]=w[1];
    w=ap_vcast_vi32_from_vi16(a); W3[i][0]=w[0]; W3[i][1]=w[1];
    w=ap_vcast_vu32_from_vu16(a); W4[i][0]=w[0]; W4[i][1]=w[1];
    w=ap_vcast_vi32_from_vu16(a); W5[i][0]=w[0]; W5[i][1]=w[1];
    w=ap_vcast_vu16_from_vi8(a); W6[i][0]=w[0]; W6[i][1]=w[1];
    Nn1[i]=ap_vcast_vi8_from_vi16(a,b); Nn2[i]=ap_vcast_vu8_from_vi16(a,b); Nn3[i]=ap_vcast_vi16_from_vi32(a,b);
    Nn4[i]=ap_vcast_vu16_from_vu32(a,b); Nn5[i]=ap_vcast_vu8_from_vu16(a,b);
    S1[i]=ap_vcast_vu8_from_vi8(a); S2[i]=ap_vcast_vi16_from_vu16(a); S3[i]=ap_vcast_vu32_from_vi32(a);
  }
  return 0; }
