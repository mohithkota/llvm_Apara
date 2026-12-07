#include <apara_c.h>
#define N 32
int A[N] __attribute__((aligned(8))); unsigned char B[4*N] __attribute__((aligned(8))); long long R[16];
int n=N, sh=1;
__attribute__((noinline)) int f_alias(int *p, int *q, int k){ ap_st_i32(p, k); int a=ap_ld_i32(q); ap_st_i32(q, k+1); int b=*p; *p=b*2; int c=(int)ap_ld_i32(q); return a*100+b*10+c; }
__attribute__((noinline)) long long f_cross(unsigned char *b, int *w){ ap_st_u8(b+1, 0xAB); ap_st_u8(b+2,0xCD); ap_word x=ap_ld_be32(b); *w = 77; ap_word y=ap_ld_u32(b); return x*3+y; }
int main(void){
  for(int i=0;i<N;i++) A[i]=i*3;
  for(int i=0;i<4*N;i++) B[i]=(unsigned char)(i*11);
  R[0]=f_alias(&A[3],&A[3],10); R[1]=f_alias(&A[4],&A[5],20);
  R[2]=f_cross(B+8,&A[10]);
  /* store macro then overlapping wider macro load */
  for(int i=0;i<8;i++) ap_st_u8(&B[i], i+200);
  R[3]=ap_ld_be64(B); R[4]=ap_ld_u64(B);
  ap_st_u64(B+8, 0x0102030405060708ULL); R[5]=B[8]; R[6]=B[15]; R[7]=ap_ld_u16(B+10);
  ap_st_u16(B+16, 0xBEEF); R[8]=ap_ld_u8(B+16); R[9]=B[17]; R[10]=ap_ld_u32(B+16);
  for(int i=1;i<n;i++){ ap_st_i32(&A[i], ap_add_i32(A[i-1], A[i]) ); A[i-1] = A[i-1] ^ ap_ld_i32(&A[i]); }
  unsigned long long s=0; for(int i=0;i<N;i++) s=s*5+(unsigned)A[i]; R[11]=(long long)s;
  return 0; }
