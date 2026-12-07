#include <apara_c.h>
static volatile const long long IN[10]={0x0000000000000080LL,0x00000000000000ffLL,0x000000000000007fLL,0x1234567812345680LL,0xffffffffffffff7fLL,0x00000000ffff8000LL,0x0000000100000001LL,0x7fffffff7fffffffLL,0x00000000deadbeefLL,0x8000000000000001LL};
long long X[10]; long long R[10][12]; long long C[10][12]; int n=10;
int main(void){
  for(int i=0;i<10;i++) X[i]=IN[i];
  for(int i=0;i<n;i++){ ap_word a=X[i], b=X[(i+1)%10];
    R[i][0]=ap_add_i8(a,b); R[i][1]=ap_sub_i8(a,b); R[i][2]=ap_mul_i16(a,b); R[i][3]=ap_add_i32(a,b);
    R[i][4]=ap_and_i8(a,b); R[i][5]=ap_xor_i16(a,b); R[i][6]=ap_nor_i32(a,b); R[i][7]=ap_addi_i8(a,5);
    R[i][8]=ap_addi_i16(a,-3); R[i][9]=ap_addi_i32(a,100); R[i][10]=ap_add_i4(a,b); R[i][11]=ap_mul_i4(a,b);
    C[i][0]=ap_cmov_gt_i8(a,1,2); C[i][1]=ap_cmov_lt_i8(a,1,2); C[i][2]=ap_cmov_eq_i16(a,1,2); C[i][3]=ap_cmov_ge_i32(a,1,2);
    C[i][4]=ap_cmov_le_u8(a,1,2); C[i][5]=ap_cmov_ne_u32(a,1,2); C[i][6]=ap_cmov_gt_i4(a,1,2); C[i][7]=ap_cmov_lt_u4(a,1,2);
    C[i][8]=ap_cmov_eq_i64(a,1,2); C[i][9]=ap_cmov_ge_u16(a,1,2); C[i][10]=ap_cmov_le_i32(a,1,2); C[i][11]=ap_cmov_lt_i16(a,1,2);
  }
  return 0; }
