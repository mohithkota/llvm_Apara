#include <apara_c.h>
static const unsigned long long tA_u32[42]={0x0ULL, 0x8000000000000000ULL, 0x1ULL, 0x8000000000000001ULL, 0x2ULL, 0x8000000000000002ULL, 0x3ULL, 0x8000000000000003ULL, 0xffffffffULL, 0x80000000ffffffffULL, 0x7fffffffULL, 0x800000007fffffffULL, 0x80000000ULL, 0x8000000080000000ULL, 0xfffffffeULL, 0x80000000fffffffeULL, 0x5ULL, 0x8000000000000005ULL, 0x7ULL, 0x8000000000000007ULL, 0x55ULL, 0x8000000000000055ULL, 0xaaULL, 0x80000000000000aaULL, 0x9cfbac6e7687a66eULL, 0x237751aa4462ebfcULL, 0xad38835eddd6ff55ULL, 0x80b65386569c8036ULL, 0x9acd8acde5f6db1dULL, 0x8de4ab47558298e2ULL, 0xb339a4769ddcc6f8ULL, 0x61076dc3ba6ace6cULL, 0xf23b2cc4b4174a67ULL, 0xb99de255f3868254ULL, 0x2b1e1885283b73a6ULL, 0x1c670ea90d243a16ULL, 0xdf2965b3819ad93bULL, 0x972651dafdb119a9ULL, 0x8000000000000081ULL, 0xffffffffffffffffULL, 0x7fffffffffffff80ULL, 0x123456789abcdef0ULL};
static const unsigned long long tB_u32[42]={0x8000000000000001ULL, 0x7fffffffULL, 0x8000000000000005ULL, 0x9cfbac6e7687a66eULL, 0x61076dc3ba6ace6cULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffffffULL, 0x8000000000000005ULL, 0x9cfbac6e7687a66eULL, 0x61076dc3ba6ace6cULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffffffULL, 0x8000000000000005ULL, 0x9cfbac6e7687a66eULL, 0x61076dc3ba6ace6cULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffffffULL, 0x8000000000000005ULL, 0x9cfbac6e7687a66eULL, 0x61076dc3ba6ace6cULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffffffULL, 0x8000000000000005ULL, 0x9cfbac6e7687a66eULL, 0x61076dc3ba6ace6cULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffffffULL, 0x8000000000000005ULL, 0x9cfbac6e7687a66eULL, 0x61076dc3ba6ace6cULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffffffULL, 0x8000000000000005ULL, 0x9cfbac6e7687a66eULL, 0x61076dc3ba6ace6cULL, 0x8000000000000081ULL};
ap_word A_u32[42],B_u32[42];
ap_word R_add_u32[42];
ap_word R_sub_u32[42];
ap_word R_mul_u32[42];
ap_word R_div_u32[42];
static const int sf_u32[42]={0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41};
ap_word R_or_u32[42];
ap_word R_and_u32[42];
ap_word R_xor_u32[42];
ap_word R_nor_u32[42];
ap_word R_nand_u32[42];
ap_word R_xnor_u32[42];
ap_word R_shl_u32[42];
ap_word R_shr_u32[42];
ap_word R_addi_u32[42];
ap_word R_addi2_u32[42];ap_word R_addi3_u32[42];ap_word R_addi4_u32[42];
int main(void){
 for(int i=0;i<42;i++){A_u32[i]=(ap_word)tA_u32[i];B_u32[i]=(ap_word)tB_u32[i];}
 for(int i=0;i<42;i++){R_add_u32[i]=ap_add_u32(A_u32[i],B_u32[i]);}
 for(int i=0;i<42;i++){R_sub_u32[i]=ap_sub_u32(A_u32[i],B_u32[i]);}
 for(int i=0;i<42;i++){R_mul_u32[i]=ap_mul_u32(A_u32[i],B_u32[i]);}
 for(int k=0;k<42;k++){int i=sf_u32[k];R_div_u32[i]=ap_div_u32(A_u32[i],B_u32[i]);}
 for(int i=0;i<42;i++){R_or_u32[i]=ap_or_u32(A_u32[i],B_u32[i]);}
 for(int i=0;i<42;i++){R_and_u32[i]=ap_and_u32(A_u32[i],B_u32[i]);}
 for(int i=0;i<42;i++){R_xor_u32[i]=ap_xor_u32(A_u32[i],B_u32[i]);}
 for(int i=0;i<42;i++){R_nor_u32[i]=ap_nor_u32(A_u32[i],B_u32[i]);}
 for(int i=0;i<42;i++){R_nand_u32[i]=ap_nand_u32(A_u32[i],B_u32[i]);}
 for(int i=0;i<42;i++){R_xnor_u32[i]=ap_xnor_u32(A_u32[i],B_u32[i]);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_u32[i])%64ULL); R_shl_u32[i]=ap_shl_u32(A_u32[i],s);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_u32[i])%64ULL); R_shr_u32[i]=ap_shr_u32(A_u32[i],s);}
 for(int i=0;i<42;i++){R_addi_u32[i]=ap_addi_u32(A_u32[i],1);R_addi2_u32[i]=ap_addi_u32(A_u32[i],-1);R_addi3_u32[i]=ap_addi_u32(A_u32[i],100);R_addi4_u32[i]=ap_addi_u32(A_u32[i],-77);}
 return 0;}
