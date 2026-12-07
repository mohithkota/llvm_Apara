#include <apara_c.h>
static const unsigned long long cA[40]={0x0ULL, 0xffffffffffffffffULL, 0x8000000000000000ULL, 0x7fffffffffffffffULL, 0x102030405060708ULL, 0x8080808080808080ULL, 0x7f7f7f7f7f7f7f7fULL, 0xff00ff00ff00ffULL, 0xf0f0f0f0f0f0f0f0ULL, 0x8000800080008000ULL, 0x7fff7fff7fff7fffULL, 0x8000000080000000ULL, 0x7fffffff7fffffffULL, 0xffffffff00000001ULL, 0x8888888888888888ULL, 0x7777777777777777ULL, 0x1ULL, 0x868df8de4770a1e8ULL, 0x3238dad5c7d4060eULL, 0x928721ea0e4c092dULL, 0x903193c3cc28eff1ULL, 0xda845ea241259644ULL, 0x9f5257ad90cbca83ULL, 0x75224a1ed4237596ULL, 0xd131cee041c1f582ULL, 0xbd4f49e1ae0355aeULL, 0xf9bb5a91f7c60c1fULL, 0x759e48dea1ed519aULL, 0x6b83d936582b5155ULL, 0x229035402d79f185ULL, 0x3a20ebe8ff2efddeULL, 0xaa7347b64cd24dfcULL, 0xf3277c92dc3c5f09ULL, 0xebd23f878dbb3bcaULL, 0xf048f76026aac08eULL, 0x4de74ffa649be9fbULL, 0x429cbcb660b20187ULL, 0x34a82cd29d6af3dcULL, 0x9d2e884739b16ddeULL, 0x245d61b88959d17aULL};
static const unsigned long long cB[40]={0x66c658858d3fadd6ULL, 0xc8a1a193fc7baaaULL, 0x94144fd4d619c323ULL, 0x5f3e0a3f7c4dc4c5ULL, 0x39b7d55fd3dcbc12ULL, 0x8b8ddbece5f5651eULL, 0xfddd7a73b82d8e2aULL, 0xb9acdc4aa60b1c95ULL, 0xa947b1cab0b58efdULL, 0xd3c0681627b2d87aULL, 0x366257a7ba617fd5ULL, 0xfbd6fc1eeed869c5ULL, 0x7b910b2aa3a5a18ULL, 0x772a32caa1e439dULL, 0x4a74cac1d1526550ULL, 0xeedfb9d3951584a1ULL, 0xcd79979cf32e3c6cULL, 0xf61ea5b2db72b464ULL, 0x37a06611080a635cULL, 0x4178dbdebec2e7a0ULL, 0x78056db986c4e32cULL, 0x59ae269da327ea7cULL, 0x8be467705c1de82dULL, 0xde3779ccefa88734ULL, 0xa1f93f953ece7661ULL, 0x64c66f308ae629a6ULL, 0x2cd2f026a5a6d906ULL, 0x7b53c2d06d2ec39aULL, 0x61f00dd107896250ULL, 0x15c7353709328b8bULL, 0x16d842ec883e2008ULL, 0xb324971ec68a6acdULL, 0x3e6f9d4b203b0d9fULL, 0xfb96b94ab7199a96ULL, 0x7a883da525759bb4ULL, 0x8ebdb79f85f37977ULL, 0x6396bcef5981681aULL, 0x46944a642c3eb553ULL, 0xbef53748f5f0057fULL, 0x716c90d888cf3460ULL};
ap_word A[40],B[40];
ap_word R_vu4_vu4[40];
ap_word R_vu8_vu8[40];
ap_word R_vu16_vu16[40];
ap_word R_vu32_vu32[40];
ap_word R_vu8_vu4[80];
ap_word R_vu16_vu8[80];
ap_word R_vu32_vu16[80];
ap_word R_vu4_vu8[40];
ap_word R_vu8_vu16[40];
ap_word R_vu16_vu32[40];
int main(void){
 for(int i=0;i<40;i++){A[i]=(ap_word)cA[i];B[i]=(ap_word)cB[i];}
 for(int i=0;i<40;i++){R_vu4_vu4[i]=ap_vcast_vu4_from_vu4(A[i]);}
 for(int i=0;i<40;i++){R_vu8_vu8[i]=ap_vcast_vu8_from_vu8(A[i]);}
 for(int i=0;i<40;i++){R_vu16_vu16[i]=ap_vcast_vu16_from_vu16(A[i]);}
 for(int i=0;i<40;i++){R_vu32_vu32[i]=ap_vcast_vu32_from_vu32(A[i]);}
 for(int i=0;i<40;i++){ap_u128 v=ap_vcast_vu8_from_vu4(A[i]);R_vu8_vu4[2*i]=v[0];R_vu8_vu4[2*i+1]=v[1];}
 for(int i=0;i<40;i++){ap_u128 v=ap_vcast_vu16_from_vu8(A[i]);R_vu16_vu8[2*i]=v[0];R_vu16_vu8[2*i+1]=v[1];}
 for(int i=0;i<40;i++){ap_u128 v=ap_vcast_vu32_from_vu16(A[i]);R_vu32_vu16[2*i]=v[0];R_vu32_vu16[2*i+1]=v[1];}
 for(int i=0;i<40;i++){R_vu4_vu8[i]=ap_vcast_vu4_from_vu8(A[i],B[i]);}
 for(int i=0;i<40;i++){R_vu8_vu16[i]=ap_vcast_vu8_from_vu16(A[i],B[i]);}
 for(int i=0;i<40;i++){R_vu16_vu32[i]=ap_vcast_vu16_from_vu32(A[i],B[i]);}
 return 0;}
