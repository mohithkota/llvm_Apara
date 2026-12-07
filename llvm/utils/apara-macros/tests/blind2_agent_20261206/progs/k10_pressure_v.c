#include <apara_c.h>
long long g[36]; long long out[36]; long long chk1, chk2; int seed=5;
static volatile const long long TI[36]={1,2,3,5,8,13,21,34,55,89,144,233,377,610,987,1597,2584,4181,6765,10946,17711,28657,46368,75025,121393,196418,317811,514229,832040,1346269,2178309,3524578,5702887,9227465,14930352,24157817};
int main(void){
  for(int i=0;i<36;i++) g[i]=TI[i]*seed;
  ap_word a0=g[0],a1=g[1],a2=g[2],a3=g[3],a4=g[4],a5=g[5],a6=g[6],a7=g[7],a8=g[8],a9=g[9],a10=g[10],a11=g[11],a12=g[12],a13=g[13],a14=g[14],a15=g[15];
  ap_word a16=g[16],a17=g[17],a18=g[18],a19=g[19],a20=g[20],a21=g[21],a22=g[22],a23=g[23],a24=g[24],a25=g[25],a26=g[26],a27=g[27],a28=g[28],a29=g[29],a30=g[30],a31=g[31];
  for(int it=0;it<3;it++){
    a0=ap_add_i64(a0,a31); a1=ap_sub_i64(a1,a30); a2=ap_xor_i64(a2,a29); a3=ap_mul_i64(a3,a28);
    a4=ap_add_i32(a4,a27); a5=ap_sub_i16(a5,a26); a6=ap_and_u64(a6,a25); a7=ap_or_u32(a7,a24);
    a8=ap_shl_u64(a8,it+1); a9=ap_shr_i64(a9,it+2); a10=ap_nor_i64(a10,a23); a11=ap_nand_u64(a11,a22);
    a12=ap_xnor_i64(a12,a21); a13=ap_addi_i64(a13,17); a14=ap_add_u16(a14,a20); a15=ap_mul_u32(a15,a19);
    a16=ap_cmov_gt_i64(a0,a16,a1); a17=ap_cmov_lt_i64(a2,a17,a3); a18=ap_cmov_eq_i32(a4,a18,a5); a19=ap_cmov_ne_i16(a6,a19,a7);
    a20=ap_add_i64(a20,a8); a21=ap_add_i64(a21,a9); a22=ap_xor_i64(a22,a10); a23=ap_add_i64(a23,a11);
    a24=ap_add_i64(a24,a12); a25=ap_add_i64(a25,a13); a26=ap_add_i64(a26,a14); a27=ap_add_i64(a27,a15);
    a28=ap_add_i64(a28,a16); a29=ap_add_i64(a29,a17); a30=ap_xor_i64(a30,a18); a31=ap_add_i64(a31,a19);
  }
  out[0]=a0;out[1]=a1;out[2]=a2;out[3]=a3;out[4]=a4;out[5]=a5;out[6]=a6;out[7]=a7;out[8]=a8;out[9]=a9;out[10]=a10;out[11]=a11;out[12]=a12;out[13]=a13;out[14]=a14;out[15]=a15;
  out[16]=a16;out[17]=a17;out[18]=a18;out[19]=a19;out[20]=a20;out[21]=a21;out[22]=a22;out[23]=a23;out[24]=a24;out[25]=a25;out[26]=a26;out[27]=a27;out[28]=a28;out[29]=a29;out[30]=a30;out[31]=a31;
  long long s=0; for(int i=0;i<32;i++) s^=(long long)((unsigned long long)out[i]*(unsigned)(i+1)); chk1=s;
  return 0; }
