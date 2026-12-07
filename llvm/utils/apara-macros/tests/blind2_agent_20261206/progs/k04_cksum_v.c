#include <apara_c.h>
#define N 32
static volatile const unsigned char T[N*4]={
1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,
0,0,0,0,255,255,255,255,128,0,128,0,1,0,0,1,17,34,51,68,85,102,119,136,153,170,187,204,221,238,255,0,
9,8,7,6,5,4,3,2,1,0,99,98,97,96,95,94,250,251,252,253,254,255,0,1,2,3,4,5,6,7,8,9,
31,41,59,26,53,58,97,93,23,84,62,64,33,83,27,95,2,88,41,97,16,93,99,37,51,5,82,9,74,94,45,92};
unsigned char buf[N*4] __attribute__((aligned(8)));
unsigned int c1,c2,x1,x2; long long w1,w2; int nw=N;
int main(void){
  for(int i=0;i<N*4;i++) buf[i]=T[i];
  ap_word a=0x12345678, x=0;
  for(int i=0;i<nw;i++){ ap_word w=ap_ld_be32(buf+4*i);
    a=ap_and_u64(ap_add_u64(a,w), 0xffffffffLL);
    x=ap_xor_u64(x, ap_shl_u64(w, i&15)); x=ap_xor_u64(x, ap_shr_u64(x,17)); }
  c1=(unsigned)a; x1=(unsigned)x; w1=x;
  unsigned int ca=0x12345678; unsigned long long xx=0;
  for(int i=0;i<nw;i++){ unsigned int w=((unsigned)buf[4*i]<<24)|((unsigned)buf[4*i+1]<<16)|((unsigned)buf[4*i+2]<<8)|buf[4*i+3];
    ca=ca+w; xx^=(unsigned long long)w<<(i&15); xx^=xx>>17; }
  c2=ca; x2=(unsigned)xx; w2=(long long)xx;
  return 0; }
