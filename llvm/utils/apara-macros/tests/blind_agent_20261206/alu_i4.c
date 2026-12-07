#include <apara_c.h>
static const unsigned long long tA_i4[42]={0x0ULL, 0x8000000000000000ULL, 0x1ULL, 0x8000000000000001ULL, 0x2ULL, 0x8000000000000002ULL, 0x3ULL, 0x8000000000000003ULL, 0xfULL, 0x800000000000000fULL, 0x7ULL, 0x8000000000000007ULL, 0x8ULL, 0x8000000000000008ULL, 0xeULL, 0x800000000000000eULL, 0x5ULL, 0x8000000000000005ULL, 0x7ULL, 0x8000000000000007ULL, 0x5ULL, 0x8000000000000005ULL, 0xaULL, 0x800000000000000aULL, 0x8f16adf91b7584a2ULL, 0x27c4d1c386bbc4cULL, 0xed4d57b1e2feb894ULL, 0x8e510617311d8a3cULL, 0x9e9c616612e7696aULL, 0xce42c8218072e8c3ULL, 0x5f4b3b2e4b06ce60ULL, 0xb810e766ec9d2866ULL, 0x8a05a6c4647159cULL, 0x42e3d437204e52dbULL, 0xa902931cd447e35bULL, 0xa2b8f1ff1fd42a29ULL, 0x7d4bedc51431193eULL, 0x648a7dd06839eb90ULL, 0x8000000000000081ULL, 0xffffffffffffffffULL, 0x7fffffffffffff80ULL, 0x123456789abcdef0ULL};
static const unsigned long long tB_i4[42]={0x8000000000000001ULL, 0x7ULL, 0x8000000000000005ULL, 0x8f16adf91b7584a2ULL, 0xb810e766ec9d2866ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7ULL, 0x8000000000000005ULL, 0x8f16adf91b7584a2ULL, 0xb810e766ec9d2866ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7ULL, 0x8000000000000005ULL, 0x8f16adf91b7584a2ULL, 0xb810e766ec9d2866ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7ULL, 0x8000000000000005ULL, 0x8f16adf91b7584a2ULL, 0xb810e766ec9d2866ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7ULL, 0x8000000000000005ULL, 0x8f16adf91b7584a2ULL, 0xb810e766ec9d2866ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7ULL, 0x8000000000000005ULL, 0x8f16adf91b7584a2ULL, 0xb810e766ec9d2866ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7ULL, 0x8000000000000005ULL, 0x8f16adf91b7584a2ULL, 0xb810e766ec9d2866ULL, 0x8000000000000081ULL};
ap_word A_i4[42],B_i4[42];
ap_word R_add_i4[42];
ap_word R_sub_i4[42];
ap_word R_mul_i4[42];
ap_word R_div_i4[42];
static const int sf_i4[42]={0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41};
ap_word R_or_i4[42];
ap_word R_and_i4[42];
ap_word R_xor_i4[42];
ap_word R_nor_i4[42];
ap_word R_nand_i4[42];
ap_word R_xnor_i4[42];
ap_word R_shl_i4[42];
ap_word R_shr_i4[42];
ap_word R_addi_i4[42];
ap_word R_addi2_i4[42];ap_word R_addi3_i4[42];ap_word R_addi4_i4[42];
int main(void){
 for(int i=0;i<42;i++){A_i4[i]=(ap_word)tA_i4[i];B_i4[i]=(ap_word)tB_i4[i];}
 for(int i=0;i<42;i++){R_add_i4[i]=ap_add_i4(A_i4[i],B_i4[i]);}
 for(int i=0;i<42;i++){R_sub_i4[i]=ap_sub_i4(A_i4[i],B_i4[i]);}
 for(int i=0;i<42;i++){R_mul_i4[i]=ap_mul_i4(A_i4[i],B_i4[i]);}
 for(int k=0;k<42;k++){int i=sf_i4[k];R_div_i4[i]=ap_div_i4(A_i4[i],B_i4[i]);}
 for(int i=0;i<42;i++){R_or_i4[i]=ap_or_i4(A_i4[i],B_i4[i]);}
 for(int i=0;i<42;i++){R_and_i4[i]=ap_and_i4(A_i4[i],B_i4[i]);}
 for(int i=0;i<42;i++){R_xor_i4[i]=ap_xor_i4(A_i4[i],B_i4[i]);}
 for(int i=0;i<42;i++){R_nor_i4[i]=ap_nor_i4(A_i4[i],B_i4[i]);}
 for(int i=0;i<42;i++){R_nand_i4[i]=ap_nand_i4(A_i4[i],B_i4[i]);}
 for(int i=0;i<42;i++){R_xnor_i4[i]=ap_xnor_i4(A_i4[i],B_i4[i]);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_i4[i])%8ULL); R_shl_i4[i]=ap_shl_i4(A_i4[i],s);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_i4[i])%8ULL); R_shr_i4[i]=ap_shr_i4(A_i4[i],s);}
 for(int i=0;i<42;i++){R_addi_i4[i]=ap_addi_i4(A_i4[i],1);R_addi2_i4[i]=ap_addi_i4(A_i4[i],-1);R_addi3_i4[i]=ap_addi_i4(A_i4[i],100);R_addi4_i4[i]=ap_addi_i4(A_i4[i],-77);}
 return 0;}
