#include <apara_c.h>
static const unsigned long long cT_i64[42]={0x0ULL, 0x0ULL, 0x1ULL, 0x1ULL, 0x2ULL, 0x2ULL, 0x3ULL, 0x3ULL, 0xffffffffffffffffULL, 0xffffffffffffffffULL, 0x7fffffffffffffffULL, 0x7fffffffffffffffULL, 0x8000000000000000ULL, 0x8000000000000000ULL, 0xfffffffffffffffeULL, 0xfffffffffffffffeULL, 0x5ULL, 0x5ULL, 0x7ULL, 0x7ULL, 0x55ULL, 0x55ULL, 0xaaULL, 0xaaULL, 0x5002635f5bffffbULL, 0xc54e6f4abb5e253dULL, 0x1b9ef9654a4f9d4ULL, 0xd1553cfdce84821dULL, 0x1adccb0f2aac70eaULL, 0x138b59841e3ce260ULL, 0x5e6641cb5467820bULL, 0x33fc3422dcbe0111ULL, 0xfc36c8056421e6d3ULL, 0x2beb42979f15cd1dULL, 0xa6cb16d68da3271ULL, 0x3e6d3d6f894ce598ULL, 0xdc9bf8a52e018eefULL, 0x9cfb87b19abda1eULL, 0x8000000000000081ULL, 0xffffffffffffffffULL, 0x7fffffffffffff80ULL, 0x123456789abcdef0ULL};
static const unsigned long long cX_i64[42]={0x1fbabececd4286fdULL, 0x29cbd326d3fc3cb2ULL, 0x8fc16c114094e2b1ULL, 0x5784c5df6a2fea7cULL, 0x12764e13ec63d12aULL, 0x9f84d55e599293edULL, 0x8aa1db6afdd6b6a1ULL, 0xd03d6e7b3330caaeULL, 0x183b1e4dd73ae137ULL, 0xb8da90fe0a7cba17ULL, 0x76010545aae65ce7ULL, 0xca0f2277ce385638ULL, 0x7a3209328c2ee816ULL, 0x21d358dea1f91d08ULL, 0x382e355ae9ed755aULL, 0x26097abdff0ee651ULL, 0xdc4adad22de82be4ULL, 0x2ebfb53b85ce7d8eULL, 0x89bde8970a34a1e7ULL, 0x8169d1660e784afULL, 0x76508ef72524c47cULL, 0x364ab871290656f7ULL, 0x713bfff39ff54878ULL, 0xfe9a8ca15a0d01fULL, 0x1260f674276d0255ULL, 0x211fa6f50281f20cULL, 0xb2f8d70ed04412deULL, 0x1f9387893e62f05dULL, 0x78c1262f12817033ULL, 0x8fb4c4909efb48e1ULL, 0x6afc55b2b7b2bf6dULL, 0xd48a5849a16b1ecaULL, 0x7a7957758c238712ULL, 0x30236bb488da8a0cULL, 0x6e74c4adb8365d89ULL, 0x6a010594f6d6258ULL, 0xc36086a3d7b650edULL, 0x6634830b1a13d98ULL, 0xe1a5bf4fdbb220e8ULL, 0xb90fa1cbe3fc2203ULL, 0x7c765830d6f2aa74ULL, 0xa1a94a1e84e8061eULL};
static const unsigned long long cO_i64[42]={0xb6c531b185b83129ULL, 0x4cd114bbbd2eef1ULL, 0xc8efb8c9943dfad4ULL, 0x40ff42e10725ba36ULL, 0x5d5fa55eabb4835ULL, 0xc79b80e232f7682fULL, 0xe172ee427c02d493ULL, 0x1ff8edaf73cf3944ULL, 0x3156a0b417e1d825ULL, 0x3e7418eb9408cf8bULL, 0x1671d14b971f3205ULL, 0xe3c7aca4d02757d7ULL, 0xa70220509cb6f16dULL, 0x1a30c0c94e7b8b5cULL, 0xcc924ec0909e6bd9ULL, 0x2ad8d71df58cb526ULL, 0x12dc22d7a2fbf493ULL, 0xa7aabebfd8035badULL, 0x6ae67fc702e59cb6ULL, 0xd2604e16b0890364ULL, 0xffd9ade63612a24aULL, 0x63cd89b829ad8454ULL, 0x8a998ce954c98b3fULL, 0x3d3e65d02d877c5aULL, 0x2fa217a615f11591ULL, 0xdadeb0b336073781ULL, 0xdbe4c93a3afc3558ULL, 0x9758a0ee3fdb2bc8ULL, 0xb0173e49cc82c8a5ULL, 0xbbf7a625154c04f4ULL, 0xa01cc1c9333e42d6ULL, 0x62e36b950dfd0cf5ULL, 0xb4a137258198a3a0ULL, 0x8237dc2d3aa6d803ULL, 0xe9ff96c387e1acd4ULL, 0x7acb07653cdd37ddULL, 0xb58b2fa4324f7ca8ULL, 0x20765ee7cea76caULL, 0xddf7475212570f9eULL, 0x4a5a2af5e275c22cULL, 0x164c0067900496aeULL, 0x39c003bb653268fcULL};
ap_word T_i64[42],X_i64[42],O_i64[42];
ap_word C_eq_i64[42];
ap_word C_gt_i64[42];
ap_word C_lt_i64[42];
ap_word C_ge_i64[42];
ap_word C_le_i64[42];
ap_word C_ne_i64[42];
int main(void){
 for(int i=0;i<42;i++){T_i64[i]=(ap_word)cT_i64[i];X_i64[i]=(ap_word)cX_i64[i];O_i64[i]=(ap_word)cO_i64[i];}
 for(int i=0;i<42;i++){C_eq_i64[i]=ap_cmov_eq_i64(T_i64[i],X_i64[i],O_i64[i]);}
 for(int i=0;i<42;i++){C_gt_i64[i]=ap_cmov_gt_i64(T_i64[i],X_i64[i],O_i64[i]);}
 for(int i=0;i<42;i++){C_lt_i64[i]=ap_cmov_lt_i64(T_i64[i],X_i64[i],O_i64[i]);}
 for(int i=0;i<42;i++){C_ge_i64[i]=ap_cmov_ge_i64(T_i64[i],X_i64[i],O_i64[i]);}
 for(int i=0;i<42;i++){C_le_i64[i]=ap_cmov_le_i64(T_i64[i],X_i64[i],O_i64[i]);}
 for(int i=0;i<42;i++){C_ne_i64[i]=ap_cmov_ne_i64(T_i64[i],X_i64[i],O_i64[i]);}
 return 0;}
