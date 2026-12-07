#include <apara_c.h>
static const unsigned long long cS[32]={0x8081828384858687ULL, 0xffffffffffffffffULL, 0x1000200030004ULL, 0x7f80ff00fe01807fULL, 0x8b3c72704605d205ULL, 0x66a4029c4137d03bULL, 0x34aef651e67da72ULL, 0x4f8edbd7e20d6ed8ULL, 0x7c437fe3e2ba9360ULL, 0xa5cf65a8f02f4bddULL, 0xca486ec2c31db496ULL, 0x6d243fe94aa5674bULL, 0xf6f747f5312d0626ULL, 0xa0f2de479141e816ULL, 0xabe92b6f8a4ac5f8ULL, 0x4d4a80c2e2159c1ULL, 0x61be9f36ef992d2fULL, 0x9a23f29884f91591ULL, 0x8cf5081551ece066ULL, 0x3239e4c4f9d49f30ULL, 0x3b4d2605abdc4b97ULL, 0xa4c36b83b07804b0ULL, 0xf2773e92aca4e21ULL, 0xa0ddafbf119c87f7ULL, 0xb847e2be64d03e7ULL, 0x3aacf32a9df6affaULL, 0xc8db9aa2ef92b460ULL, 0xa47dc5d9d344670ULL, 0x34d1778a67b7ce5bULL, 0xe9f9381aedd3241fULL, 0x379caf4bd8e4d41eULL, 0x1868a657a03c541eULL};
unsigned char buf[256];
unsigned char buf2[256];
ap_word BE64[8],BE32[16];ap_word V128[16],V256[16];
int main(void){
 for(int i=0;i<32;i++){ap_st_u64(buf+8*i,(ap_word)cS[i]);ap_st_u64(buf2+8*i,0);}
 for(int i=0;i<8;i++){BE64[i]=ap_ld_be64(buf+i*8);}
 for(int i=0;i<16;i++){BE32[i]=ap_ld_be32(buf+i*4);}
 for(int i=0;i<4;i++){ap_u128 v=ap_ld_u128(buf+i*16);V128[2*i]=v[0];V128[2*i+1]=v[1];ap_st_u128(buf2+(3-i)*16,v);}
 for(int i=0;i<3;i++){ap_u256 v=ap_ld_u256(buf+i*32);V256[4*i]=v[0];V256[4*i+1]=v[1];V256[4*i+2]=v[2];V256[4*i+3]=v[3];ap_st_u256(buf2+(2-i)*32+32,v);}
 return 0;}
