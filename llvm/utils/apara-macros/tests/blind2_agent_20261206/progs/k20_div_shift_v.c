#include <apara_c.h>
static volatile const long long TA[12]={100,-100,7,-7,1000000007LL,-1000000007LL,255,-255,1LL<<40,-(1LL<<40),12345,3};
static volatile const long long TB[12]={3,3,-2,-2,10,-10,16,-16,7,-7,1,-5};
long long A[12],B[12],Q[12][10]; int n=12;
int main(void){
  for(int i=0;i<12;i++){A[i]=TA[i];B[i]=TB[i];}
  for(int i=0;i<n;i++){ ap_word a=A[i], b=B[i];
    Q[i][0]=ap_div_i64(a,b); Q[i][1]=ap_div_i32(a,b); Q[i][2]=ap_div_i16(a,b); Q[i][3]=ap_div_i8(a,b);
    Q[i][4]=ap_div_u64(a,b); Q[i][5]=ap_div_u32(a,b&0xff); Q[i][6]=ap_div_u8(a,(b&0x7f)+1);
    Q[i][7]=ap_shl_i32(a,i+1); Q[i][8]=ap_shr_i64(a,i+1); Q[i][9]=ap_shr_u32(a,(i&7)+1);
  }
  return 0; }
