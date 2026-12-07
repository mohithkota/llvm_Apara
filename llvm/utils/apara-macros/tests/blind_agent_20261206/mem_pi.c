#include <apara_c.h>
static const unsigned long long cS[32]={0x8081828384858687ULL, 0xffffffffffffffffULL, 0x1000200030004ULL, 0x7f80ff00fe01807fULL, 0xa30b1d70f487d493ULL, 0x9b02169b1dbadcb2ULL, 0x726b7f134dc46846ULL, 0x4e3e9a09e0073434ULL, 0x2d5cc0c2f51d9077ULL, 0xf6a1c2b0362a4a49ULL, 0x2dc586a315216c69ULL, 0x2123f75727337b92ULL, 0x10b2b2e4ad38024ULL, 0x3dfe30e964a8b186ULL, 0x5598c029480e35f9ULL, 0xa63dde6b728d851ULL, 0x1139edc786f2896cULL, 0x71f84dff2c64956eULL, 0x5027ef7f67816fb5ULL, 0xfc34fd3ae47db3e8ULL, 0x919086822518e37eULL, 0xa896bf78649fa0e6ULL, 0x84937d927b7901fcULL, 0x62df6276293ec8f9ULL, 0x7b8656751416ee5bULL, 0x8723d6e62979a63bULL, 0x1f4649cb9c7a7e3bULL, 0x1d81447075ab1eb6ULL, 0xcc81f0d6eb70605cULL, 0x7624e38f5cd06996ULL, 0xd915061ce1858a24ULL, 0x18b52e9fdd6d4f92ULL};
unsigned char buf[256];
unsigned char buf2[256];
ap_word P_i8_1[10];long long ixf_i8_1;
ap_word P_i8_2[10];long long ixf_i8_2;
ap_word Pn_i8[10];long long ixn_i8;
ap_word P_i16_1[10];long long ixf_i16_1;
ap_word P_i16_2[10];long long ixf_i16_2;
ap_word Pn_i16[10];long long ixn_i16;
ap_word P_i32_1[10];long long ixf_i32_1;
ap_word P_i32_2[10];long long ixf_i32_2;
ap_word Pn_i32[10];long long ixn_i32;
ap_word P_i64_1[10];long long ixf_i64_1;
ap_word P_i64_2[10];long long ixf_i64_2;
ap_word Pn_i64[10];long long ixn_i64;
ap_word P_u8_1[10];long long ixf_u8_1;
ap_word P_u8_2[10];long long ixf_u8_2;
ap_word Pn_u8[10];long long ixn_u8;
ap_word P_u16_1[10];long long ixf_u16_1;
ap_word P_u16_2[10];long long ixf_u16_2;
ap_word Pn_u16[10];long long ixn_u16;
ap_word P_u32_1[10];long long ixf_u32_1;
ap_word P_u32_2[10];long long ixf_u32_2;
ap_word Pn_u32[10];long long ixn_u32;
ap_word P_u64_1[10];long long ixf_u64_1;
ap_word P_u64_2[10];long long ixf_u64_2;
ap_word Pn_u64[10];long long ixn_u64;
int main(void){
 for(int i=0;i<32;i++){ap_st_u64(buf+8*i,(ap_word)cS[i]);ap_st_u64(buf2+8*i,0);}
 {long long ix=0; for(int i=0;i<10;i++){P_i8_1[i]=ap_ldpi_i8(buf,&ix,1);} ixf_i8_1=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_i8_2[i]=ap_ldpi_i8(buf,&ix,2);} ixf_i8_2=ix;}
 {long long ix=120; for(int i=0;i<10;i++){Pn_i8[i]=ap_ldpi_i8(buf,&ix,-1);} ixn_i8=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_i16_1[i]=ap_ldpi_i16(buf,&ix,1);} ixf_i16_1=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_i16_2[i]=ap_ldpi_i16(buf,&ix,2);} ixf_i16_2=ix;}
 {long long ix=120; for(int i=0;i<10;i++){Pn_i16[i]=ap_ldpi_i16(buf,&ix,-1);} ixn_i16=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_i32_1[i]=ap_ldpi_i32(buf,&ix,1);} ixf_i32_1=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_i32_2[i]=ap_ldpi_i32(buf,&ix,2);} ixf_i32_2=ix;}
 {long long ix=120; for(int i=0;i<10;i++){Pn_i32[i]=ap_ldpi_i32(buf,&ix,-1);} ixn_i32=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_i64_1[i]=ap_ldpi_i64(buf,&ix,1);} ixf_i64_1=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_i64_2[i]=ap_ldpi_i64(buf,&ix,2);} ixf_i64_2=ix;}
 {long long ix=120; for(int i=0;i<10;i++){Pn_i64[i]=ap_ldpi_i64(buf,&ix,-1);} ixn_i64=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_u8_1[i]=ap_ldpi_u8(buf,&ix,1);} ixf_u8_1=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_u8_2[i]=ap_ldpi_u8(buf,&ix,2);} ixf_u8_2=ix;}
 {long long ix=120; for(int i=0;i<10;i++){Pn_u8[i]=ap_ldpi_u8(buf,&ix,-1);} ixn_u8=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_u16_1[i]=ap_ldpi_u16(buf,&ix,1);} ixf_u16_1=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_u16_2[i]=ap_ldpi_u16(buf,&ix,2);} ixf_u16_2=ix;}
 {long long ix=120; for(int i=0;i<10;i++){Pn_u16[i]=ap_ldpi_u16(buf,&ix,-1);} ixn_u16=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_u32_1[i]=ap_ldpi_u32(buf,&ix,1);} ixf_u32_1=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_u32_2[i]=ap_ldpi_u32(buf,&ix,2);} ixf_u32_2=ix;}
 {long long ix=120; for(int i=0;i<10;i++){Pn_u32[i]=ap_ldpi_u32(buf,&ix,-1);} ixn_u32=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_u64_1[i]=ap_ldpi_u64(buf,&ix,1);} ixf_u64_1=ix;}
 {long long ix=0; for(int i=0;i<10;i++){P_u64_2[i]=ap_ldpi_u64(buf,&ix,2);} ixf_u64_2=ix;}
 {long long ix=120; for(int i=0;i<10;i++){Pn_u64[i]=ap_ldpi_u64(buf,&ix,-1);} ixn_u64=ix;}
 return 0;}
