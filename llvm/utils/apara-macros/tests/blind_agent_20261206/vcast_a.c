#include <apara_c.h>
static const unsigned long long cA[40]={0x0ULL, 0xffffffffffffffffULL, 0x8000000000000000ULL, 0x7fffffffffffffffULL, 0x102030405060708ULL, 0x8080808080808080ULL, 0x7f7f7f7f7f7f7f7fULL, 0xff00ff00ff00ffULL, 0xf0f0f0f0f0f0f0f0ULL, 0x8000800080008000ULL, 0x7fff7fff7fff7fffULL, 0x8000000080000000ULL, 0x7fffffff7fffffffULL, 0xffffffff00000001ULL, 0x8888888888888888ULL, 0x7777777777777777ULL, 0x1ULL, 0x7b5568426f35f0bbULL, 0x193988fdb97b9177ULL, 0xd887fcd589455269ULL, 0x77ed2c9a7f3469ceULL, 0xb463f678d424a7d7ULL, 0xf8a4e64b399a6833ULL, 0xc11499e7f9caa3c6ULL, 0x2e7863c784a311bfULL, 0x3266a721194ccd3fULL, 0xd525d424bcebbae7ULL, 0x206f8b4d3a767c08ULL, 0xa08c2dbdf91688e3ULL, 0xf4a11b92aeff0f0dULL, 0x9578905433fe9756ULL, 0xbaaaefdef67cfdb5ULL, 0xba6a5f5c526b99d7ULL, 0xe4dd9639f40ea04cULL, 0x8253f813018f87e6ULL, 0x52d564e74c49e50eULL, 0xc28ac680a06489a4ULL, 0xdb59025346eb704cULL, 0x160550fd55c5d083ULL, 0x14ffb8ff1aa3c702ULL};
static const unsigned long long cB[40]={0x4ae8edd29b0b0e18ULL, 0x390caaa1d8cad78cULL, 0x56490d74e0b04b7ULL, 0xfebf09efac18c5daULL, 0xe3edb9ef885673e1ULL, 0x2399f5c4b2fdbb85ULL, 0x4ceca28bfec8e882ULL, 0x98e9b94789afbfc6ULL, 0x1d82b46b5d50f958ULL, 0xf441e0cb7a4f4386ULL, 0x4e16594cb668616bULL, 0xf8ff1b87ff94ae3dULL, 0xb26c32a8fbd34d4fULL, 0xd21409c34d9d9289ULL, 0xdc2cb9181850fc2eULL, 0x128af5fdf2a56dd6ULL, 0x1a3ffd98348c29afULL, 0x999d4659ae6c7231ULL, 0xcdae138d257966fcULL, 0xabf238f480739a98ULL, 0x5d4a7d0bb959f8c6ULL, 0x6d77fdd9f3e771c5ULL, 0xaa03ced85beadcb1ULL, 0x11566916cc18ac8ULL, 0xe006520cce7d4745ULL, 0xf8bfd4e7849dc685ULL, 0xf09ec3491bbbc496ULL, 0xf95b138556ed9b5fULL, 0x8c91b8e23d3f2280ULL, 0xb88bf289c1f47e34ULL, 0x42407620a5ce4a8dULL, 0x3907ffbc161d72fdULL, 0x864f445d7ff1c960ULL, 0x5b5a9de3c5ea209bULL, 0xed0ab88ad6ac67b7ULL, 0x87ec7535b948798dULL, 0x2a49bde59535f3ccULL, 0x77cd97b17c5588d4ULL, 0x11f2194cf3c13b99ULL, 0x1549e1ae772b7df7ULL};
ap_word A[40],B[40];
ap_word R_vi4_vi4[40];
ap_word R_vi8_vi8[40];
ap_word R_vi16_vi16[40];
ap_word R_vi32_vi32[40];
ap_word R_vi8_vi4[80];
ap_word R_vi16_vi8[80];
ap_word R_vi32_vi16[80];
ap_word R_vi4_vi8[40];
ap_word R_vi8_vi16[40];
ap_word R_vi16_vi32[40];
int main(void){
 for(int i=0;i<40;i++){A[i]=(ap_word)cA[i];B[i]=(ap_word)cB[i];}
 for(int i=0;i<40;i++){R_vi4_vi4[i]=ap_vcast_vi4_from_vi4(A[i]);}
 for(int i=0;i<40;i++){R_vi8_vi8[i]=ap_vcast_vi8_from_vi8(A[i]);}
 for(int i=0;i<40;i++){R_vi16_vi16[i]=ap_vcast_vi16_from_vi16(A[i]);}
 for(int i=0;i<40;i++){R_vi32_vi32[i]=ap_vcast_vi32_from_vi32(A[i]);}
 for(int i=0;i<40;i++){ap_u128 v=ap_vcast_vi8_from_vi4(A[i]);R_vi8_vi4[2*i]=v[0];R_vi8_vi4[2*i+1]=v[1];}
 for(int i=0;i<40;i++){ap_u128 v=ap_vcast_vi16_from_vi8(A[i]);R_vi16_vi8[2*i]=v[0];R_vi16_vi8[2*i+1]=v[1];}
 for(int i=0;i<40;i++){ap_u128 v=ap_vcast_vi32_from_vi16(A[i]);R_vi32_vi16[2*i]=v[0];R_vi32_vi16[2*i+1]=v[1];}
 for(int i=0;i<40;i++){R_vi4_vi8[i]=ap_vcast_vi4_from_vi8(A[i],B[i]);}
 for(int i=0;i<40;i++){R_vi8_vi16[i]=ap_vcast_vi8_from_vi16(A[i],B[i]);}
 for(int i=0;i<40;i++){R_vi16_vi32[i]=ap_vcast_vi16_from_vi32(A[i],B[i]);}
 return 0;}
