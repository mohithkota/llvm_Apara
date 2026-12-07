#include <apara_c.h>
static const unsigned long long tA_u4[42]={0x0ULL, 0x8000000000000000ULL, 0x1ULL, 0x8000000000000001ULL, 0x2ULL, 0x8000000000000002ULL, 0x3ULL, 0x8000000000000003ULL, 0xfULL, 0x800000000000000fULL, 0x7ULL, 0x8000000000000007ULL, 0x8ULL, 0x8000000000000008ULL, 0xeULL, 0x800000000000000eULL, 0x5ULL, 0x8000000000000005ULL, 0x7ULL, 0x8000000000000007ULL, 0x5ULL, 0x8000000000000005ULL, 0xaULL, 0x800000000000000aULL, 0x26b949692e5dfe8cULL, 0x320a4737c2b3abe1ULL, 0x1d9a88096d37374ULL, 0x623d7cfa9ae7a342ULL, 0x27db4ecf72c2c267ULL, 0x1c342505f877031bULL, 0x5cf8aa4059a91e1cULL, 0x2b7228fcd4a55577ULL, 0x9fc5360df5ca32ebULL, 0xa0c510089ce5ef7eULL, 0x16774fe181e290aaULL, 0x313fc7e8db9b92c9ULL, 0x3f9300cba98666acULL, 0xc2c0ac2cda95957aULL, 0x8000000000000081ULL, 0xffffffffffffffffULL, 0x7fffffffffffff80ULL, 0x123456789abcdef0ULL};
static const unsigned long long tB_u4[42]={0x8000000000000001ULL, 0x7ULL, 0x8000000000000005ULL, 0x26b949692e5dfe8cULL, 0x2b7228fcd4a55577ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7ULL, 0x8000000000000005ULL, 0x26b949692e5dfe8cULL, 0x2b7228fcd4a55577ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7ULL, 0x8000000000000005ULL, 0x26b949692e5dfe8cULL, 0x2b7228fcd4a55577ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7ULL, 0x8000000000000005ULL, 0x26b949692e5dfe8cULL, 0x2b7228fcd4a55577ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7ULL, 0x8000000000000005ULL, 0x26b949692e5dfe8cULL, 0x2b7228fcd4a55577ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7ULL, 0x8000000000000005ULL, 0x26b949692e5dfe8cULL, 0x2b7228fcd4a55577ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7ULL, 0x8000000000000005ULL, 0x26b949692e5dfe8cULL, 0x2b7228fcd4a55577ULL, 0x8000000000000081ULL};
ap_word A_u4[42],B_u4[42];
ap_word R_add_u4[42];
ap_word R_sub_u4[42];
ap_word R_mul_u4[42];
ap_word R_div_u4[42];
static const int sf_u4[42]={0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41};
ap_word R_or_u4[42];
ap_word R_and_u4[42];
ap_word R_xor_u4[42];
ap_word R_nor_u4[42];
ap_word R_nand_u4[42];
ap_word R_xnor_u4[42];
ap_word R_shl_u4[42];
ap_word R_shr_u4[42];
ap_word R_addi_u4[42];
ap_word R_addi2_u4[42];ap_word R_addi3_u4[42];ap_word R_addi4_u4[42];
int main(void){
 for(int i=0;i<42;i++){A_u4[i]=(ap_word)tA_u4[i];B_u4[i]=(ap_word)tB_u4[i];}
 for(int i=0;i<42;i++){R_add_u4[i]=ap_add_u4(A_u4[i],B_u4[i]);}
 for(int i=0;i<42;i++){R_sub_u4[i]=ap_sub_u4(A_u4[i],B_u4[i]);}
 for(int i=0;i<42;i++){R_mul_u4[i]=ap_mul_u4(A_u4[i],B_u4[i]);}
 for(int k=0;k<42;k++){int i=sf_u4[k];R_div_u4[i]=ap_div_u4(A_u4[i],B_u4[i]);}
 for(int i=0;i<42;i++){R_or_u4[i]=ap_or_u4(A_u4[i],B_u4[i]);}
 for(int i=0;i<42;i++){R_and_u4[i]=ap_and_u4(A_u4[i],B_u4[i]);}
 for(int i=0;i<42;i++){R_xor_u4[i]=ap_xor_u4(A_u4[i],B_u4[i]);}
 for(int i=0;i<42;i++){R_nor_u4[i]=ap_nor_u4(A_u4[i],B_u4[i]);}
 for(int i=0;i<42;i++){R_nand_u4[i]=ap_nand_u4(A_u4[i],B_u4[i]);}
 for(int i=0;i<42;i++){R_xnor_u4[i]=ap_xnor_u4(A_u4[i],B_u4[i]);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_u4[i])%64ULL); R_shl_u4[i]=ap_shl_u4(A_u4[i],s);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_u4[i])%64ULL); R_shr_u4[i]=ap_shr_u4(A_u4[i],s);}
 for(int i=0;i<42;i++){R_addi_u4[i]=ap_addi_u4(A_u4[i],1);R_addi2_u4[i]=ap_addi_u4(A_u4[i],-1);R_addi3_u4[i]=ap_addi_u4(A_u4[i],100);R_addi4_u4[i]=ap_addi_u4(A_u4[i],-77);}
 return 0;}
