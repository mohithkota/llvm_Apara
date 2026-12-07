#include <apara_c.h>
static const unsigned long long cS[32]={0x8081828384858687ULL, 0xffffffffffffffffULL, 0x1000200030004ULL, 0x7f80ff00fe01807fULL, 0x5b3f9d6f99029742ULL, 0xf7ad61ff583ee7b6ULL, 0x7d9217e00061f82cULL, 0x876d287a58b07149ULL, 0xe5a032c6d2ba9053ULL, 0x9277fa246c6723e8ULL, 0x2a6c6cf6946fe30fULL, 0x1f3a0a332965f116ULL, 0x54eb3c766d7aec1aULL, 0x92329bce5e424306ULL, 0xa1b160822378aceaULL, 0xddbaa9543f103b87ULL, 0xe5992fe2182528c0ULL, 0x99085b6bde5d15edULL, 0xc60d06c680b79b0fULL, 0xea95deea83e4c2b4ULL, 0xc383fe3c5a498deULL, 0x10cfd600b0bab0f8ULL, 0x4a44fa7e4bfac0b6ULL, 0xa3fc616fe2e9943eULL, 0x1251646b8e8686dcULL, 0x823b5af6f500bc47ULL, 0x934c2d9e464a1db6ULL, 0x4e0a1c559b3dbaeULL, 0xce0a066810fc4c5eULL, 0x164908a8cde98055ULL, 0x3418f6369fcc6dd3ULL, 0xd1c29528cf1eda83ULL};
unsigned char buf[256];
unsigned char buf2[256];
ap_word LF_i8[8],LV_i8[40];
static const unsigned cIx_i8[40]={192,154,17,88,24,246,227,27,138,100,202,121,209,96,143,72,167,232,219,122,189,205,77,45,13,137,220,106,26,133,190,60,34,190,14,90,99,180,87,185};
ap_word LF_i16[8],LV_i16[40];
static const unsigned cIx_i16[40]={102,22,122,126,97,4,74,49,47,113,1,23,48,38,11,31,15,125,118,79,92,101,114,103,87,98,74,39,52,117,84,86,79,35,55,75,31,1,48,46};
ap_word LF_i32[8],LV_i32[40];
static const unsigned cIx_i32[40]={44,24,32,43,33,24,44,31,40,43,13,34,33,53,38,42,25,24,25,24,11,13,2,15,18,13,50,6,15,13,26,35,47,39,53,10,42,7,13,52};
ap_word LF_i64[8],LV_i64[40];
static const unsigned cIx_i64[40]={23,21,29,21,7,27,6,12,22,6,12,9,8,12,4,26,15,13,27,31,11,1,21,26,12,9,7,30,8,0,6,16,5,17,17,8,25,26,29,15};
ap_word LF_u8[8],LV_u8[40];
static const unsigned cIx_u8[40]={111,181,100,163,245,21,28,25,18,45,42,173,137,112,96,19,41,212,252,253,38,195,80,204,55,84,115,227,119,165,205,72,100,155,240,247,92,137,236,50};
ap_word LF_u16[8],LV_u16[40];
static const unsigned cIx_u16[40]={10,4,109,121,3,92,3,111,33,110,86,12,85,42,119,124,29,121,102,27,61,76,81,14,55,39,12,74,13,76,105,106,36,117,115,2,0,120,42,3};
ap_word LF_u32[8],LV_u32[40];
static const unsigned cIx_u32[40]={51,20,32,1,62,53,39,51,47,63,29,33,41,53,9,7,3,43,5,25,8,10,42,57,58,40,4,2,25,10,55,61,15,16,5,15,32,54,9,23};
ap_word LF_u64[8],LV_u64[40];
static const unsigned cIx_u64[40]={4,24,23,11,24,30,21,20,18,7,14,1,4,15,11,28,18,17,30,14,16,25,19,0,25,12,16,0,20,17,27,12,15,12,2,6,8,1,16,8};
int main(void){
 for(int i=0;i<32;i++){ap_st_u64(buf+8*i,(ap_word)cS[i]);ap_st_u64(buf2+8*i,0);}
 LF_i8[0]=ap_ld_i8(buf+0);
 LF_i8[1]=ap_ld_i8(buf+37);
 LF_i8[2]=ap_ld_i8(buf+74);
 LF_i8[3]=ap_ld_i8(buf+111);
 LF_i8[4]=ap_ld_i8(buf+148);
 LF_i8[5]=ap_ld_i8(buf+185);
 LF_i8[6]=ap_ld_i8(buf+222);
 LF_i8[7]=ap_ld_i8(buf+3);
 for(int i=0;i<40;i++){LV_i8[i]=ap_ld_i8(buf+cIx_i8[i]*1);}
 LF_i16[0]=ap_ld_i16(buf+0);
 LF_i16[1]=ap_ld_i16(buf+74);
 LF_i16[2]=ap_ld_i16(buf+148);
 LF_i16[3]=ap_ld_i16(buf+222);
 LF_i16[4]=ap_ld_i16(buf+40);
 LF_i16[5]=ap_ld_i16(buf+114);
 LF_i16[6]=ap_ld_i16(buf+188);
 LF_i16[7]=ap_ld_i16(buf+6);
 for(int i=0;i<40;i++){LV_i16[i]=ap_ld_i16(buf+cIx_i16[i]*2);}
 LF_i32[0]=ap_ld_i32(buf+0);
 LF_i32[1]=ap_ld_i32(buf+148);
 LF_i32[2]=ap_ld_i32(buf+40);
 LF_i32[3]=ap_ld_i32(buf+188);
 LF_i32[4]=ap_ld_i32(buf+80);
 LF_i32[5]=ap_ld_i32(buf+228);
 LF_i32[6]=ap_ld_i32(buf+120);
 LF_i32[7]=ap_ld_i32(buf+12);
 for(int i=0;i<40;i++){LV_i32[i]=ap_ld_i32(buf+cIx_i32[i]*4);}
 LF_i64[0]=ap_ld_i64(buf+0);
 LF_i64[1]=ap_ld_i64(buf+40);
 LF_i64[2]=ap_ld_i64(buf+80);
 LF_i64[3]=ap_ld_i64(buf+120);
 LF_i64[4]=ap_ld_i64(buf+160);
 LF_i64[5]=ap_ld_i64(buf+200);
 LF_i64[6]=ap_ld_i64(buf+240);
 LF_i64[7]=ap_ld_i64(buf+24);
 for(int i=0;i<40;i++){LV_i64[i]=ap_ld_i64(buf+cIx_i64[i]*8);}
 LF_u8[0]=ap_ld_u8(buf+0);
 LF_u8[1]=ap_ld_u8(buf+37);
 LF_u8[2]=ap_ld_u8(buf+74);
 LF_u8[3]=ap_ld_u8(buf+111);
 LF_u8[4]=ap_ld_u8(buf+148);
 LF_u8[5]=ap_ld_u8(buf+185);
 LF_u8[6]=ap_ld_u8(buf+222);
 LF_u8[7]=ap_ld_u8(buf+3);
 for(int i=0;i<40;i++){LV_u8[i]=ap_ld_u8(buf+cIx_u8[i]*1);}
 LF_u16[0]=ap_ld_u16(buf+0);
 LF_u16[1]=ap_ld_u16(buf+74);
 LF_u16[2]=ap_ld_u16(buf+148);
 LF_u16[3]=ap_ld_u16(buf+222);
 LF_u16[4]=ap_ld_u16(buf+40);
 LF_u16[5]=ap_ld_u16(buf+114);
 LF_u16[6]=ap_ld_u16(buf+188);
 LF_u16[7]=ap_ld_u16(buf+6);
 for(int i=0;i<40;i++){LV_u16[i]=ap_ld_u16(buf+cIx_u16[i]*2);}
 LF_u32[0]=ap_ld_u32(buf+0);
 LF_u32[1]=ap_ld_u32(buf+148);
 LF_u32[2]=ap_ld_u32(buf+40);
 LF_u32[3]=ap_ld_u32(buf+188);
 LF_u32[4]=ap_ld_u32(buf+80);
 LF_u32[5]=ap_ld_u32(buf+228);
 LF_u32[6]=ap_ld_u32(buf+120);
 LF_u32[7]=ap_ld_u32(buf+12);
 for(int i=0;i<40;i++){LV_u32[i]=ap_ld_u32(buf+cIx_u32[i]*4);}
 LF_u64[0]=ap_ld_u64(buf+0);
 LF_u64[1]=ap_ld_u64(buf+40);
 LF_u64[2]=ap_ld_u64(buf+80);
 LF_u64[3]=ap_ld_u64(buf+120);
 LF_u64[4]=ap_ld_u64(buf+160);
 LF_u64[5]=ap_ld_u64(buf+200);
 LF_u64[6]=ap_ld_u64(buf+240);
 LF_u64[7]=ap_ld_u64(buf+24);
 for(int i=0;i<40;i++){LV_u64[i]=ap_ld_u64(buf+cIx_u64[i]*8);}
 return 0;}
