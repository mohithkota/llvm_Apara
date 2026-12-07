#include <apara_c.h>
static const unsigned long long tA_i64[42]={0x0ULL, 0x0ULL, 0x1ULL, 0x1ULL, 0x2ULL, 0x2ULL, 0x3ULL, 0x3ULL, 0xffffffffffffffffULL, 0xffffffffffffffffULL, 0x7fffffffffffffffULL, 0x7fffffffffffffffULL, 0x8000000000000000ULL, 0x8000000000000000ULL, 0xfffffffffffffffeULL, 0xfffffffffffffffeULL, 0x5ULL, 0x5ULL, 0x7ULL, 0x7ULL, 0x55ULL, 0x55ULL, 0xaaULL, 0xaaULL, 0x4164d8399f767c45ULL, 0xb0c11fdecb91ce37ULL, 0xa6eb8c9ebd69fe29ULL, 0xd7210dff076ce2efULL, 0x3fc1ea36f17fd374ULL, 0x2827688de6a16a3bULL, 0xde5271007814e8a2ULL, 0x1a1afe878b33e968ULL, 0xbb2edb20035b7399ULL, 0x2e9c82b1478c281dULL, 0x63b229f1c4069545ULL, 0x126a1e48cc11d357ULL, 0x71e0c07e9e115e4bULL, 0xf8eb18b900745130ULL, 0x8000000000000081ULL, 0xffffffffffffffffULL, 0x7fffffffffffff80ULL, 0x123456789abcdef0ULL};
static const unsigned long long tB_i64[42]={0x1ULL, 0x7fffffffffffffffULL, 0x5ULL, 0x4164d8399f767c45ULL, 0x1a1afe878b33e968ULL, 0x8000000000000081ULL, 0x1ULL, 0x7fffffffffffffffULL, 0x5ULL, 0x4164d8399f767c45ULL, 0x1a1afe878b33e968ULL, 0x8000000000000081ULL, 0x1ULL, 0x7fffffffffffffffULL, 0x5ULL, 0x4164d8399f767c45ULL, 0x1a1afe878b33e968ULL, 0x8000000000000081ULL, 0x1ULL, 0x7fffffffffffffffULL, 0x5ULL, 0x4164d8399f767c45ULL, 0x1a1afe878b33e968ULL, 0x8000000000000081ULL, 0x1ULL, 0x7fffffffffffffffULL, 0x5ULL, 0x4164d8399f767c45ULL, 0x1a1afe878b33e968ULL, 0x8000000000000081ULL, 0x1ULL, 0x7fffffffffffffffULL, 0x5ULL, 0x4164d8399f767c45ULL, 0x1a1afe878b33e968ULL, 0x8000000000000081ULL, 0x1ULL, 0x7fffffffffffffffULL, 0x5ULL, 0x4164d8399f767c45ULL, 0x1a1afe878b33e968ULL, 0x8000000000000081ULL};
ap_word A_i64[42],B_i64[42];
ap_word R_add_i64[42];
ap_word R_sub_i64[42];
ap_word R_mul_i64[42];
ap_word R_div_i64[42];
static const int sf_i64[42]={0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41};
ap_word R_or_i64[42];
ap_word R_and_i64[42];
ap_word R_xor_i64[42];
ap_word R_nor_i64[42];
ap_word R_nand_i64[42];
ap_word R_xnor_i64[42];
ap_word R_shl_i64[42];
ap_word R_shr_i64[42];
ap_word R_addi_i64[42];
ap_word R_addi2_i64[42];ap_word R_addi3_i64[42];ap_word R_addi4_i64[42];
int main(void){
 for(int i=0;i<42;i++){A_i64[i]=(ap_word)tA_i64[i];B_i64[i]=(ap_word)tB_i64[i];}
 for(int i=0;i<42;i++){R_add_i64[i]=ap_add_i64(A_i64[i],B_i64[i]);}
 for(int i=0;i<42;i++){R_sub_i64[i]=ap_sub_i64(A_i64[i],B_i64[i]);}
 for(int i=0;i<42;i++){R_mul_i64[i]=ap_mul_i64(A_i64[i],B_i64[i]);}
 for(int k=0;k<42;k++){int i=sf_i64[k];R_div_i64[i]=ap_div_i64(A_i64[i],B_i64[i]);}
 for(int i=0;i<42;i++){R_or_i64[i]=ap_or_i64(A_i64[i],B_i64[i]);}
 for(int i=0;i<42;i++){R_and_i64[i]=ap_and_i64(A_i64[i],B_i64[i]);}
 for(int i=0;i<42;i++){R_xor_i64[i]=ap_xor_i64(A_i64[i],B_i64[i]);}
 for(int i=0;i<42;i++){R_nor_i64[i]=ap_nor_i64(A_i64[i],B_i64[i]);}
 for(int i=0;i<42;i++){R_nand_i64[i]=ap_nand_i64(A_i64[i],B_i64[i]);}
 for(int i=0;i<42;i++){R_xnor_i64[i]=ap_xnor_i64(A_i64[i],B_i64[i]);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_i64[i])%64ULL); R_shl_i64[i]=ap_shl_i64(A_i64[i],s);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_i64[i])%64ULL); R_shr_i64[i]=ap_shr_i64(A_i64[i],s);}
 for(int i=0;i<42;i++){R_addi_i64[i]=ap_addi_i64(A_i64[i],1);R_addi2_i64[i]=ap_addi_i64(A_i64[i],-1);R_addi3_i64[i]=ap_addi_i64(A_i64[i],100);R_addi4_i64[i]=ap_addi_i64(A_i64[i],-77);}
 return 0;}
