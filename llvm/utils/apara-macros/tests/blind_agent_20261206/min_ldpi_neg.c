#include <apara_c.h>
unsigned char buf[64]; ap_word r0, r1, ixo;
int main(void){ for(int i=0;i<8;i++) ap_st_u64(buf+8*i,(long long)(0x0101010101010101ULL*(unsigned)(i+1)));
 long long ix=24; r0=ap_ldpi_i64(buf,&ix,-1); r1=ap_ldpi_i64(buf,&ix,-1); ixo=ix; return 0;}
