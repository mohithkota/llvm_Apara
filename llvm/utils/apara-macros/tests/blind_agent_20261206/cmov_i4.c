#include <apara_c.h>
static const unsigned long long cT_i4[42]={0x0ULL, 0x8000000000000000ULL, 0x1ULL, 0x8000000000000001ULL, 0x2ULL, 0x8000000000000002ULL, 0x3ULL, 0x8000000000000003ULL, 0xfULL, 0x800000000000000fULL, 0x7ULL, 0x8000000000000007ULL, 0x8ULL, 0x8000000000000008ULL, 0xeULL, 0x800000000000000eULL, 0x5ULL, 0x8000000000000005ULL, 0x7ULL, 0x8000000000000007ULL, 0x5ULL, 0x8000000000000005ULL, 0xaULL, 0x800000000000000aULL, 0x476189975a3adb32ULL, 0xcbc408cc5521660fULL, 0xb61a9cd649dda6ebULL, 0x1c1e7ff6efacd5b5ULL, 0x86c3a301c26ffa8cULL, 0xc991c531484f4071ULL, 0xc425b3f436f40f27ULL, 0x5c2948beed69fbbaULL, 0x5d98c6e3459294efULL, 0x6c2703c4f353a133ULL, 0x430cb17fcc1b543cULL, 0x40d84d62daf9ac7fULL, 0x8d548aae4921bf73ULL, 0x8e1a44aa0569d765ULL, 0x8000000000000081ULL, 0xffffffffffffffffULL, 0x7fffffffffffff80ULL, 0x123456789abcdef0ULL};
static const unsigned long long cX_i4[42]={0xd5b9fe5cf69bdcf3ULL, 0x672f666d35f9377fULL, 0x760b3c5ef4c30307ULL, 0x469970498e2eac2aULL, 0xcad5e297e6b1e665ULL, 0x60067d39d169a3f8ULL, 0xdb427e4829116759ULL, 0xa371db42a606e864ULL, 0x2e3ee8c41fc493caULL, 0x9a4e9ef10171f4dfULL, 0x25c9686f65408c73ULL, 0xd9fbcdb5c6042444ULL, 0x299c3bcf90efb625ULL, 0x2ac177c63150e5faULL, 0x6b0c57ed75739f8ULL, 0xaa6bb2bde9ed477dULL, 0xf85b406d3cbac810ULL, 0xcca5ae8772bcbe19ULL, 0xec1ce9d2a346d908ULL, 0x633dbabce6fff3d9ULL, 0x9fb61a632069dab0ULL, 0xc1c1aef28dcfc5fbULL, 0xd6ddd9df7f1305aULL, 0x3f4158639bedfe39ULL, 0x9e6bfff5b7a13d67ULL, 0xedb03041c6637d6aULL, 0xb6c4fd4281d228e1ULL, 0xb09429924a33f4fbULL, 0x56b60bcd9722c9a6ULL, 0xae8b4cca8736c105ULL, 0x8adfffdc57e06e14ULL, 0xf17f6920daaafe5cULL, 0xff9a1b805ced7e2eULL, 0x66d82f697bcad7c4ULL, 0xfdb82bcc2f1c53eULL, 0x19f046a5d05668aeULL, 0x4cc6382ee3f4fca3ULL, 0x6f38a9c7a6c9253aULL, 0x3d6350f040a5ff52ULL, 0xd2f13d67d8ed6793ULL, 0xb4f741aae8c7ac9eULL, 0x6ffb6348b6f9706fULL};
static const unsigned long long cO_i4[42]={0xe34d871bc4575a62ULL, 0xcd1576338379e94eULL, 0xe6d47d347e54d4d7ULL, 0x4113ee60952acffeULL, 0xee7754225ae27eeULL, 0x95d9a429ad0cbe1dULL, 0x53a66ed1dc80d916ULL, 0xdf9564b2a2a146dULL, 0x467045a0c0fe15ddULL, 0xb22bbf7eb4c858fbULL, 0xb7c1fc5f1efa1095ULL, 0xc8360ba60cfc01cfULL, 0xe2eaf4a09869be8cULL, 0xe2cbb9ab3819fe4dULL, 0x8646b8ad4f52e577ULL, 0x3769fd689f053821ULL, 0xcde62b6ba69cd421ULL, 0xba2be4d3bfae0535ULL, 0x5b730cad91766f62ULL, 0x74a813d25570084bULL, 0xb0873a0f0334fccaULL, 0x79bb7c341d3110bcULL, 0xd272e229315d32c4ULL, 0x1e7c63528678f5e3ULL, 0x987daa20b858e304ULL, 0xb3fd605358a9235ULL, 0xb990292663cce251ULL, 0x1aa1beebefb902cbULL, 0xad9e5431668e57baULL, 0x26c878bab694de26ULL, 0xfb50c6709e54fe19ULL, 0xa4b7f979a8e45869ULL, 0xef4b9bf07a09bac9ULL, 0x9f393d78b8ae077ULL, 0x71fad878b369e102ULL, 0xca3ef52293f9f60ULL, 0x794ff27ecc7b2201ULL, 0xc150f4d3df74d068ULL, 0xfedc95a70c0ec96bULL, 0xef1d54db32b81f27ULL, 0x284fe16c3fb0fe60ULL, 0x9ff42451826a804ULL};
ap_word T_i4[42],X_i4[42],O_i4[42];
ap_word C_eq_i4[42];
ap_word C_gt_i4[42];
ap_word C_lt_i4[42];
ap_word C_ge_i4[42];
ap_word C_le_i4[42];
ap_word C_ne_i4[42];
int main(void){
 for(int i=0;i<42;i++){T_i4[i]=(ap_word)cT_i4[i];X_i4[i]=(ap_word)cX_i4[i];O_i4[i]=(ap_word)cO_i4[i];}
 for(int i=0;i<42;i++){C_eq_i4[i]=ap_cmov_eq_i4(T_i4[i],X_i4[i],O_i4[i]);}
 for(int i=0;i<42;i++){C_gt_i4[i]=ap_cmov_gt_i4(T_i4[i],X_i4[i],O_i4[i]);}
 for(int i=0;i<42;i++){C_lt_i4[i]=ap_cmov_lt_i4(T_i4[i],X_i4[i],O_i4[i]);}
 for(int i=0;i<42;i++){C_ge_i4[i]=ap_cmov_ge_i4(T_i4[i],X_i4[i],O_i4[i]);}
 for(int i=0;i<42;i++){C_le_i4[i]=ap_cmov_le_i4(T_i4[i],X_i4[i],O_i4[i]);}
 for(int i=0;i<42;i++){C_ne_i4[i]=ap_cmov_ne_i4(T_i4[i],X_i4[i],O_i4[i]);}
 return 0;}
