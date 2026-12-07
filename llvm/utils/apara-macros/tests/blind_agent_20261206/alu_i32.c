#include <apara_c.h>
static const unsigned long long tA_i32[42]={0x0ULL, 0x8000000000000000ULL, 0x1ULL, 0x8000000000000001ULL, 0x2ULL, 0x8000000000000002ULL, 0x3ULL, 0x8000000000000003ULL, 0xffffffffULL, 0x80000000ffffffffULL, 0x7fffffffULL, 0x800000007fffffffULL, 0x80000000ULL, 0x8000000080000000ULL, 0xfffffffeULL, 0x80000000fffffffeULL, 0x5ULL, 0x8000000000000005ULL, 0x7ULL, 0x8000000000000007ULL, 0x55ULL, 0x8000000000000055ULL, 0xaaULL, 0x80000000000000aaULL, 0x4da4f9fc3c6da5d7ULL, 0x656412a9b8a1abcdULL, 0x1710cf5327ac435aULL, 0x66ceab360512bd13ULL, 0x4a14876aeaff1a09ULL, 0xc3e1b258fd724452ULL, 0x8534f45738d048ecULL, 0x46d4ac7a5c3902b3ULL, 0xd3addccb2c33be0aULL, 0x36e2f24b43000de0ULL, 0x6905269ed6f0b09ULL, 0xce80c4b0a4042bb3ULL, 0x459142deccea2645ULL, 0x4f5253a02a318785ULL, 0x8000000000000081ULL, 0xffffffffffffffffULL, 0x7fffffffffffff80ULL, 0x123456789abcdef0ULL};
static const unsigned long long tB_i32[42]={0x8000000000000001ULL, 0x7fffffffULL, 0x8000000000000005ULL, 0x4da4f9fc3c6da5d7ULL, 0x46d4ac7a5c3902b3ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffffffULL, 0x8000000000000005ULL, 0x4da4f9fc3c6da5d7ULL, 0x46d4ac7a5c3902b3ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffffffULL, 0x8000000000000005ULL, 0x4da4f9fc3c6da5d7ULL, 0x46d4ac7a5c3902b3ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffffffULL, 0x8000000000000005ULL, 0x4da4f9fc3c6da5d7ULL, 0x46d4ac7a5c3902b3ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffffffULL, 0x8000000000000005ULL, 0x4da4f9fc3c6da5d7ULL, 0x46d4ac7a5c3902b3ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffffffULL, 0x8000000000000005ULL, 0x4da4f9fc3c6da5d7ULL, 0x46d4ac7a5c3902b3ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffffffULL, 0x8000000000000005ULL, 0x4da4f9fc3c6da5d7ULL, 0x46d4ac7a5c3902b3ULL, 0x8000000000000081ULL};
ap_word A_i32[42],B_i32[42];
ap_word R_add_i32[42];
ap_word R_sub_i32[42];
ap_word R_mul_i32[42];
ap_word R_div_i32[42];
static const int sf_i32[42]={0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41};
ap_word R_or_i32[42];
ap_word R_and_i32[42];
ap_word R_xor_i32[42];
ap_word R_nor_i32[42];
ap_word R_nand_i32[42];
ap_word R_xnor_i32[42];
ap_word R_shl_i32[42];
ap_word R_shr_i32[42];
ap_word R_addi_i32[42];
ap_word R_addi2_i32[42];ap_word R_addi3_i32[42];ap_word R_addi4_i32[42];
int main(void){
 for(int i=0;i<42;i++){A_i32[i]=(ap_word)tA_i32[i];B_i32[i]=(ap_word)tB_i32[i];}
 for(int i=0;i<42;i++){R_add_i32[i]=ap_add_i32(A_i32[i],B_i32[i]);}
 for(int i=0;i<42;i++){R_sub_i32[i]=ap_sub_i32(A_i32[i],B_i32[i]);}
 for(int i=0;i<42;i++){R_mul_i32[i]=ap_mul_i32(A_i32[i],B_i32[i]);}
 for(int k=0;k<42;k++){int i=sf_i32[k];R_div_i32[i]=ap_div_i32(A_i32[i],B_i32[i]);}
 for(int i=0;i<42;i++){R_or_i32[i]=ap_or_i32(A_i32[i],B_i32[i]);}
 for(int i=0;i<42;i++){R_and_i32[i]=ap_and_i32(A_i32[i],B_i32[i]);}
 for(int i=0;i<42;i++){R_xor_i32[i]=ap_xor_i32(A_i32[i],B_i32[i]);}
 for(int i=0;i<42;i++){R_nor_i32[i]=ap_nor_i32(A_i32[i],B_i32[i]);}
 for(int i=0;i<42;i++){R_nand_i32[i]=ap_nand_i32(A_i32[i],B_i32[i]);}
 for(int i=0;i<42;i++){R_xnor_i32[i]=ap_xnor_i32(A_i32[i],B_i32[i]);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_i32[i])%64ULL); R_shl_i32[i]=ap_shl_i32(A_i32[i],s);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_i32[i])%64ULL); R_shr_i32[i]=ap_shr_i32(A_i32[i],s);}
 for(int i=0;i<42;i++){R_addi_i32[i]=ap_addi_i32(A_i32[i],1);R_addi2_i32[i]=ap_addi_i32(A_i32[i],-1);R_addi3_i32[i]=ap_addi_i32(A_i32[i],100);R_addi4_i32[i]=ap_addi_i32(A_i32[i],-77);}
 return 0;}
