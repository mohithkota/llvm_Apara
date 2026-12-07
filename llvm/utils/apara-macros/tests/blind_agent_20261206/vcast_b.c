#include <apara_c.h>
static const unsigned long long cA[40]={0x0ULL, 0xffffffffffffffffULL, 0x8000000000000000ULL, 0x7fffffffffffffffULL, 0x102030405060708ULL, 0x8080808080808080ULL, 0x7f7f7f7f7f7f7f7fULL, 0xff00ff00ff00ffULL, 0xf0f0f0f0f0f0f0f0ULL, 0x8000800080008000ULL, 0x7fff7fff7fff7fffULL, 0x8000000080000000ULL, 0x7fffffff7fffffffULL, 0xffffffff00000001ULL, 0x8888888888888888ULL, 0x7777777777777777ULL, 0x1ULL, 0x142f8ea30236beb7ULL, 0xf97f41084e1a3c75ULL, 0x395d4332bc6d4f61ULL, 0x20aa34b5d78de92fULL, 0x381c767ee5520ab0ULL, 0x3f6d04d7f8dc34f1ULL, 0x55fd1f0c2f560889ULL, 0xea9d29b342847c24ULL, 0x2209323886ed4999ULL, 0x81ce6fd2a6765c99ULL, 0x22c297cf316a4c19ULL, 0x3e70f105bde6be98ULL, 0xf2d7f4d3463fe60cULL, 0x6ecb8a7aadd90e18ULL, 0xa9f873b4a4ec35c7ULL, 0x7c48e7ab4e15270fULL, 0x1e8427666cb10475ULL, 0xa81472edaf3c4c3aULL, 0xfe84f7688d93f7d3ULL, 0x109fa9b24d8bea23ULL, 0xcc0aafc6f0334155ULL, 0x5d8b05a558793358ULL, 0xace4ee1051166fc7ULL};
static const unsigned long long cB[40]={0xfd4b96c019c97aefULL, 0xbe840b1ff2c2096bULL, 0xca670e44b22ed246ULL, 0x34938653aa71a7fdULL, 0x765818e6820ef839ULL, 0x18454e6f3075e69aULL, 0x79bfc52d035bc229ULL, 0x8408e0a68f2410a6ULL, 0xc1678fe4d146c3f8ULL, 0xdffcea5cfd88369dULL, 0x8ee93279181d9595ULL, 0xee4398b71089ece7ULL, 0xb8f527011d654b1ULL, 0x5b81387527674954ULL, 0x5e1cb4f1c0ad6241ULL, 0xa7d3dd9eacde4bd8ULL, 0xbf6f068dd01fd5f7ULL, 0xd2167dd662ddddcdULL, 0xb67778ca2b8e23a6ULL, 0x2c649ee9ddf2658fULL, 0xbd450c3cfef8a119ULL, 0x21cc66b41e40f192ULL, 0x13cd69b60ec9bee5ULL, 0xe5c4e2c71bddfeb1ULL, 0xea5c3a965206cb59ULL, 0xa26eb408a85f9781ULL, 0x67495024b17817b2ULL, 0xec06f372387f9f2eULL, 0x97c66d272c0a2150ULL, 0x9a4d91fd8931ac7cULL, 0x53106813fa9ca46cULL, 0x5fa3ad60fcf86c6dULL, 0xbff0a20e0e71a605ULL, 0xa262b0301cd1b50fULL, 0x64fe10992fdaeULL, 0x778cae0d8b13c5a6ULL, 0xcd0fe49973269a2bULL, 0xd7c7aaf3bd4fd29cULL, 0x40dd2fdc54f2a62bULL, 0xa6932f05d855126dULL};
ap_word A[40],B[40];
ap_word R_vi4_vu4[40];
ap_word R_vi8_vu8[40];
ap_word R_vi16_vu16[40];
ap_word R_vi32_vu32[40];
ap_word R_vi8_vu4[80];
ap_word R_vi16_vu8[80];
ap_word R_vi32_vu16[80];
ap_word R_vi4_vu8[40];
ap_word R_vi8_vu16[40];
ap_word R_vi16_vu32[40];
int main(void){
 for(int i=0;i<40;i++){A[i]=(ap_word)cA[i];B[i]=(ap_word)cB[i];}
 for(int i=0;i<40;i++){R_vi4_vu4[i]=ap_vcast_vi4_from_vu4(A[i]);}
 for(int i=0;i<40;i++){R_vi8_vu8[i]=ap_vcast_vi8_from_vu8(A[i]);}
 for(int i=0;i<40;i++){R_vi16_vu16[i]=ap_vcast_vi16_from_vu16(A[i]);}
 for(int i=0;i<40;i++){R_vi32_vu32[i]=ap_vcast_vi32_from_vu32(A[i]);}
 for(int i=0;i<40;i++){ap_u128 v=ap_vcast_vi8_from_vu4(A[i]);R_vi8_vu4[2*i]=v[0];R_vi8_vu4[2*i+1]=v[1];}
 for(int i=0;i<40;i++){ap_u128 v=ap_vcast_vi16_from_vu8(A[i]);R_vi16_vu8[2*i]=v[0];R_vi16_vu8[2*i+1]=v[1];}
 for(int i=0;i<40;i++){ap_u128 v=ap_vcast_vi32_from_vu16(A[i]);R_vi32_vu16[2*i]=v[0];R_vi32_vu16[2*i+1]=v[1];}
 for(int i=0;i<40;i++){R_vi4_vu8[i]=ap_vcast_vi4_from_vu8(A[i],B[i]);}
 for(int i=0;i<40;i++){R_vi8_vu16[i]=ap_vcast_vi8_from_vu16(A[i],B[i]);}
 for(int i=0;i<40;i++){R_vi16_vu32[i]=ap_vcast_vi16_from_vu32(A[i],B[i]);}
 return 0;}
