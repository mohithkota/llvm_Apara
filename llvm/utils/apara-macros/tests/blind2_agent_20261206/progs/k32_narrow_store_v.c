#include <apara_c.h>
#define N 24
static volatile const long long T[8]={0x7f,0x80,0xff,0x100,-1,-129,0x12345,0x7fffffff};
signed char B8[N] __attribute__((aligned(8))); short B16[N] __attribute__((aligned(8))); int B32[N] __attribute__((aligned(8)));
unsigned char U8[N] __attribute__((aligned(8))); unsigned short U16[N] __attribute__((aligned(8)));
long long s8,s16,s32,u8s,u16s; int n=N;
int main(void){
  for(int i=0;i<n;i++){ ap_word v=ap_add_i8(T[i&7], i*3); ap_st_i8(&B8[i], v); ap_st_i16(&B16[i], ap_mul_i16(v,v)); ap_st_i32(&B32[i], ap_add_i32(v, T[(i+1)&7]));
     ap_st_u8(&U8[i], ap_xor_u8(v,i)); ap_st_u16(&U16[i], ap_sub_u16(v,300)); }
  long long a=0,b=0,c=0,d=0,e=0; for(int i=0;i<n;i++){ a+=B8[i]*(i+1); b+=B16[i]; c+=B32[i]>>3; d+=U8[i]*7; e+=U16[i]; }
  s8=a;s16=b;s32=c;u8s=d;u16s=e; return 0; }
