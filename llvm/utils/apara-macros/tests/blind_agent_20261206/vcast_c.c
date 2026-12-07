#include <apara_c.h>
static const unsigned long long cA[40]={0x0ULL, 0xffffffffffffffffULL, 0x8000000000000000ULL, 0x7fffffffffffffffULL, 0x102030405060708ULL, 0x8080808080808080ULL, 0x7f7f7f7f7f7f7f7fULL, 0xff00ff00ff00ffULL, 0xf0f0f0f0f0f0f0f0ULL, 0x8000800080008000ULL, 0x7fff7fff7fff7fffULL, 0x8000000080000000ULL, 0x7fffffff7fffffffULL, 0xffffffff00000001ULL, 0x8888888888888888ULL, 0x7777777777777777ULL, 0x1ULL, 0xa8b58dcf8187afc1ULL, 0x9b58e9a0ab47db99ULL, 0xf177efbeda7dcaa1ULL, 0xbdfb63cb38c7dc59ULL, 0x635e02c28f423ebULL, 0xf3cc61e0ac7a6664ULL, 0x26fd948d58bba895ULL, 0x7c3a652ab1e434fbULL, 0x15c97960d9420435ULL, 0x508645b00f31c61aULL, 0x20f6675e5dfc38e7ULL, 0x10d1fdb02e5625e8ULL, 0x91e433c753137952ULL, 0x75e65d40ee820cdcULL, 0x6357f89333c064d6ULL, 0xd21031dc64e99b4dULL, 0x8bc4e59d30dd26e6ULL, 0xd6f1bc8d264fd1c4ULL, 0x569aaab11af5ddf0ULL, 0x828fce0b0ae8546aULL, 0x2d31d322c9ef37fcULL, 0x19f17fcab070e7f4ULL, 0xdbaac0f857ce44adULL};
static const unsigned long long cB[40]={0xd8ea09ebc25e5879ULL, 0xabd6677cec84c5afULL, 0x7f8d04ce413ea17aULL, 0xc170e751a783161cULL, 0x63067d1d2087286fULL, 0xed09e494abdd7afULL, 0x98bbcc195d557247ULL, 0x5e7f7d0375c77846ULL, 0x5c9734d7a1237401ULL, 0xb7a1ca3e5e1d974eULL, 0x6eca44265d7b18a3ULL, 0xe3bdcc53c8b4cb67ULL, 0xda5ef4195e878499ULL, 0xc2746cfdb12ee889ULL, 0x354958a8bf00d79bULL, 0xaba9b702e6f5b2a8ULL, 0xf3e218663a721207ULL, 0x830b3e673f6a391fULL, 0x83662285c180a442ULL, 0x874615d24882c7a6ULL, 0x95d5caef810044c7ULL, 0x54146ca9500dd6baULL, 0x87677d89e9d25734ULL, 0x32d950637fa94a40ULL, 0xa4784f0b333fb238ULL, 0x297f275ce794ccbbULL, 0x961e9a8a04c2cd26ULL, 0xb37da31647e35af1ULL, 0x9d93c5bca6d611d2ULL, 0x1b40b49a5a65bf78ULL, 0x511fdbd4ccd05dcbULL, 0x84cf8ee6fb18900bULL, 0x151e54948b54629bULL, 0xa8a28f147df5a971ULL, 0x6eafe041f2bd649dULL, 0xf51eb321a5b85509ULL, 0xac8fccc6b01a487eULL, 0x7320b1478d0d11a8ULL, 0xa0cd2003cde8f7d6ULL, 0xfab27011ddb4c0f2ULL};
ap_word A[40],B[40];
ap_word R_vu4_vi4[40];
ap_word R_vu8_vi8[40];
ap_word R_vu16_vi16[40];
ap_word R_vu32_vi32[40];
ap_word R_vu8_vi4[80];
ap_word R_vu16_vi8[80];
ap_word R_vu32_vi16[80];
ap_word R_vu4_vi8[40];
ap_word R_vu8_vi16[40];
ap_word R_vu16_vi32[40];
int main(void){
 for(int i=0;i<40;i++){A[i]=(ap_word)cA[i];B[i]=(ap_word)cB[i];}
 for(int i=0;i<40;i++){R_vu4_vi4[i]=ap_vcast_vu4_from_vi4(A[i]);}
 for(int i=0;i<40;i++){R_vu8_vi8[i]=ap_vcast_vu8_from_vi8(A[i]);}
 for(int i=0;i<40;i++){R_vu16_vi16[i]=ap_vcast_vu16_from_vi16(A[i]);}
 for(int i=0;i<40;i++){R_vu32_vi32[i]=ap_vcast_vu32_from_vi32(A[i]);}
 for(int i=0;i<40;i++){ap_u128 v=ap_vcast_vu8_from_vi4(A[i]);R_vu8_vi4[2*i]=v[0];R_vu8_vi4[2*i+1]=v[1];}
 for(int i=0;i<40;i++){ap_u128 v=ap_vcast_vu16_from_vi8(A[i]);R_vu16_vi8[2*i]=v[0];R_vu16_vi8[2*i+1]=v[1];}
 for(int i=0;i<40;i++){ap_u128 v=ap_vcast_vu32_from_vi16(A[i]);R_vu32_vi16[2*i]=v[0];R_vu32_vi16[2*i+1]=v[1];}
 for(int i=0;i<40;i++){R_vu4_vi8[i]=ap_vcast_vu4_from_vi8(A[i],B[i]);}
 for(int i=0;i<40;i++){R_vu8_vi16[i]=ap_vcast_vu8_from_vi16(A[i],B[i]);}
 for(int i=0;i<40;i++){R_vu16_vi32[i]=ap_vcast_vu16_from_vi32(A[i],B[i]);}
 return 0;}
