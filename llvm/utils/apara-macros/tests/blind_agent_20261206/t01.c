#include <apara_c.h>
ap_word g_in[6]; ap_word r_add, r_sub, r_mul, r_div, r_shl, r_shr;
static const ap_word tab[6]={0x8000000000000081LL, 5, -1, 0x7fff, -32768, 123};
int main(void){ for(int i=0;i<6;i++) g_in[i]=tab[i];
 r_add=ap_add_i16(g_in[0],g_in[1]); r_sub=ap_sub_i16(g_in[2],g_in[3]); r_mul=ap_mul_i16(g_in[4],g_in[5]);
 r_div=ap_div_i16(g_in[4],g_in[1]); r_shl=ap_shl_i16(g_in[5],g_in[1]); r_shr=ap_shr_i16(g_in[0],g_in[1]); return 0;}
