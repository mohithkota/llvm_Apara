#include <apara_c.h>
static const unsigned long long tA_i16[42]={0x0ULL, 0x8000000000000000ULL, 0x1ULL, 0x8000000000000001ULL, 0x2ULL, 0x8000000000000002ULL, 0x3ULL, 0x8000000000000003ULL, 0xffffULL, 0x800000000000ffffULL, 0x7fffULL, 0x8000000000007fffULL, 0x8000ULL, 0x8000000000008000ULL, 0xfffeULL, 0x800000000000fffeULL, 0x5ULL, 0x8000000000000005ULL, 0x7ULL, 0x8000000000000007ULL, 0x55ULL, 0x8000000000000055ULL, 0xaaULL, 0x80000000000000aaULL, 0x9b4a97b750923cebULL, 0x5bf55eb561a42163ULL, 0x34a6795b929e9a9aULL, 0x923d10c67fd994b2ULL, 0x5fa9e8a8529f035eULL, 0x38ec42650644781fULL, 0x9476311624273bfdULL, 0x43b578633074b797ULL, 0x48b08cb4a0d7d622ULL, 0xf1e1a399f82a65aaULL, 0x3a7f3b5f3d86268eULL, 0x8db4de38378426d0ULL, 0xae9963d2e49085efULL, 0xda3eabe19f5803e0ULL, 0x8000000000000081ULL, 0xffffffffffffffffULL, 0x7fffffffffffff80ULL, 0x123456789abcdef0ULL};
static const unsigned long long tB_i16[42]={0x8000000000000001ULL, 0x7fffULL, 0x8000000000000005ULL, 0x9b4a97b750923cebULL, 0x43b578633074b797ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffULL, 0x8000000000000005ULL, 0x9b4a97b750923cebULL, 0x43b578633074b797ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffULL, 0x8000000000000005ULL, 0x9b4a97b750923cebULL, 0x43b578633074b797ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffULL, 0x8000000000000005ULL, 0x9b4a97b750923cebULL, 0x43b578633074b797ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffULL, 0x8000000000000005ULL, 0x9b4a97b750923cebULL, 0x43b578633074b797ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffULL, 0x8000000000000005ULL, 0x9b4a97b750923cebULL, 0x43b578633074b797ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffULL, 0x8000000000000005ULL, 0x9b4a97b750923cebULL, 0x43b578633074b797ULL, 0x8000000000000081ULL};
ap_word A_i16[42],B_i16[42];
ap_word R_add_i16[42];
ap_word R_sub_i16[42];
ap_word R_mul_i16[42];
ap_word R_div_i16[42];
static const int sf_i16[42]={0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41};
ap_word R_or_i16[42];
ap_word R_and_i16[42];
ap_word R_xor_i16[42];
ap_word R_nor_i16[42];
ap_word R_nand_i16[42];
ap_word R_xnor_i16[42];
ap_word R_shl_i16[42];
ap_word R_shr_i16[42];
ap_word R_addi_i16[42];
ap_word R_addi2_i16[42];ap_word R_addi3_i16[42];ap_word R_addi4_i16[42];
int main(void){
 for(int i=0;i<42;i++){A_i16[i]=(ap_word)tA_i16[i];B_i16[i]=(ap_word)tB_i16[i];}
 for(int i=0;i<42;i++){R_add_i16[i]=ap_add_i16(A_i16[i],B_i16[i]);}
 for(int i=0;i<42;i++){R_sub_i16[i]=ap_sub_i16(A_i16[i],B_i16[i]);}
 for(int i=0;i<42;i++){R_mul_i16[i]=ap_mul_i16(A_i16[i],B_i16[i]);}
 for(int k=0;k<42;k++){int i=sf_i16[k];R_div_i16[i]=ap_div_i16(A_i16[i],B_i16[i]);}
 for(int i=0;i<42;i++){R_or_i16[i]=ap_or_i16(A_i16[i],B_i16[i]);}
 for(int i=0;i<42;i++){R_and_i16[i]=ap_and_i16(A_i16[i],B_i16[i]);}
 for(int i=0;i<42;i++){R_xor_i16[i]=ap_xor_i16(A_i16[i],B_i16[i]);}
 for(int i=0;i<42;i++){R_nor_i16[i]=ap_nor_i16(A_i16[i],B_i16[i]);}
 for(int i=0;i<42;i++){R_nand_i16[i]=ap_nand_i16(A_i16[i],B_i16[i]);}
 for(int i=0;i<42;i++){R_xnor_i16[i]=ap_xnor_i16(A_i16[i],B_i16[i]);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_i16[i])%64ULL); R_shl_i16[i]=ap_shl_i16(A_i16[i],s);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_i16[i])%64ULL); R_shr_i16[i]=ap_shr_i16(A_i16[i],s);}
 for(int i=0;i<42;i++){R_addi_i16[i]=ap_addi_i16(A_i16[i],1);R_addi2_i16[i]=ap_addi_i16(A_i16[i],-1);R_addi3_i16[i]=ap_addi_i16(A_i16[i],100);R_addi4_i16[i]=ap_addi_i16(A_i16[i],-77);}
 return 0;}
