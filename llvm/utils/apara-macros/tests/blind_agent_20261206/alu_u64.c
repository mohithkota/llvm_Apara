#include <apara_c.h>
static const unsigned long long tA_u64[42]={0x0ULL, 0x0ULL, 0x1ULL, 0x1ULL, 0x2ULL, 0x2ULL, 0x3ULL, 0x3ULL, 0xffffffffffffffffULL, 0xffffffffffffffffULL, 0x7fffffffffffffffULL, 0x7fffffffffffffffULL, 0x8000000000000000ULL, 0x8000000000000000ULL, 0xfffffffffffffffeULL, 0xfffffffffffffffeULL, 0x5ULL, 0x5ULL, 0x7ULL, 0x7ULL, 0x55ULL, 0x55ULL, 0xaaULL, 0xaaULL, 0x8577eb1924770d3ULL, 0x3cc0f2793fdcab8ULL, 0x7dc59a3ad035d259ULL, 0xcf84b683a749f9c5ULL, 0x7d763fb9854a9657ULL, 0xf3d06f863fffc830ULL, 0x5c74e45eff1e5befULL, 0x238123e5dc338383ULL, 0x6bd7f50361b0ee09ULL, 0x432779eeacca7f0dULL, 0x4d984bffaf949e5eULL, 0x74f942cb220adb0aULL, 0x3d4806c2fb7f6f5dULL, 0x600fecc19d02fc90ULL, 0x8000000000000081ULL, 0xffffffffffffffffULL, 0x7fffffffffffff80ULL, 0x123456789abcdef0ULL};
static const unsigned long long tB_u64[42]={0x1ULL, 0x7fffffffffffffffULL, 0x5ULL, 0x8577eb1924770d3ULL, 0x238123e5dc338383ULL, 0x8000000000000081ULL, 0x1ULL, 0x7fffffffffffffffULL, 0x5ULL, 0x8577eb1924770d3ULL, 0x238123e5dc338383ULL, 0x8000000000000081ULL, 0x1ULL, 0x7fffffffffffffffULL, 0x5ULL, 0x8577eb1924770d3ULL, 0x238123e5dc338383ULL, 0x8000000000000081ULL, 0x1ULL, 0x7fffffffffffffffULL, 0x5ULL, 0x8577eb1924770d3ULL, 0x238123e5dc338383ULL, 0x8000000000000081ULL, 0x1ULL, 0x7fffffffffffffffULL, 0x5ULL, 0x8577eb1924770d3ULL, 0x238123e5dc338383ULL, 0x8000000000000081ULL, 0x1ULL, 0x7fffffffffffffffULL, 0x5ULL, 0x8577eb1924770d3ULL, 0x238123e5dc338383ULL, 0x8000000000000081ULL, 0x1ULL, 0x7fffffffffffffffULL, 0x5ULL, 0x8577eb1924770d3ULL, 0x238123e5dc338383ULL, 0x8000000000000081ULL};
ap_word A_u64[42],B_u64[42];
ap_word R_add_u64[42];
ap_word R_sub_u64[42];
ap_word R_mul_u64[42];
ap_word R_div_u64[42];
static const int sf_u64[42]={0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41};
ap_word R_or_u64[42];
ap_word R_and_u64[42];
ap_word R_xor_u64[42];
ap_word R_nor_u64[42];
ap_word R_nand_u64[42];
ap_word R_xnor_u64[42];
ap_word R_shl_u64[42];
ap_word R_shr_u64[42];
ap_word R_addi_u64[42];
ap_word R_addi2_u64[42];ap_word R_addi3_u64[42];ap_word R_addi4_u64[42];
int main(void){
 for(int i=0;i<42;i++){A_u64[i]=(ap_word)tA_u64[i];B_u64[i]=(ap_word)tB_u64[i];}
 for(int i=0;i<42;i++){R_add_u64[i]=ap_add_u64(A_u64[i],B_u64[i]);}
 for(int i=0;i<42;i++){R_sub_u64[i]=ap_sub_u64(A_u64[i],B_u64[i]);}
 for(int i=0;i<42;i++){R_mul_u64[i]=ap_mul_u64(A_u64[i],B_u64[i]);}
 for(int k=0;k<42;k++){int i=sf_u64[k];R_div_u64[i]=ap_div_u64(A_u64[i],B_u64[i]);}
 for(int i=0;i<42;i++){R_or_u64[i]=ap_or_u64(A_u64[i],B_u64[i]);}
 for(int i=0;i<42;i++){R_and_u64[i]=ap_and_u64(A_u64[i],B_u64[i]);}
 for(int i=0;i<42;i++){R_xor_u64[i]=ap_xor_u64(A_u64[i],B_u64[i]);}
 for(int i=0;i<42;i++){R_nor_u64[i]=ap_nor_u64(A_u64[i],B_u64[i]);}
 for(int i=0;i<42;i++){R_nand_u64[i]=ap_nand_u64(A_u64[i],B_u64[i]);}
 for(int i=0;i<42;i++){R_xnor_u64[i]=ap_xnor_u64(A_u64[i],B_u64[i]);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_u64[i])%64ULL); R_shl_u64[i]=ap_shl_u64(A_u64[i],s);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_u64[i])%64ULL); R_shr_u64[i]=ap_shr_u64(A_u64[i],s);}
 for(int i=0;i<42;i++){R_addi_u64[i]=ap_addi_u64(A_u64[i],1);R_addi2_u64[i]=ap_addi_u64(A_u64[i],-1);R_addi3_u64[i]=ap_addi_u64(A_u64[i],100);R_addi4_u64[i]=ap_addi_u64(A_u64[i],-77);}
 return 0;}
