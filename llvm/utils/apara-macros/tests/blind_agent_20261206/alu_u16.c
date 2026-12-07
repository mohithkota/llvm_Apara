#include <apara_c.h>
static const unsigned long long tA_u16[42]={0x0ULL, 0x8000000000000000ULL, 0x1ULL, 0x8000000000000001ULL, 0x2ULL, 0x8000000000000002ULL, 0x3ULL, 0x8000000000000003ULL, 0xffffULL, 0x800000000000ffffULL, 0x7fffULL, 0x8000000000007fffULL, 0x8000ULL, 0x8000000000008000ULL, 0xfffeULL, 0x800000000000fffeULL, 0x5ULL, 0x8000000000000005ULL, 0x7ULL, 0x8000000000000007ULL, 0x55ULL, 0x8000000000000055ULL, 0xaaULL, 0x80000000000000aaULL, 0xf7a75ed34fe53a09ULL, 0x17a6205738d16018ULL, 0xb3a10b3510b0b46eULL, 0x103f584ad42308ULL, 0x154881a0d5b3ffc6ULL, 0x5471a4517d6c6694ULL, 0x7cb47cc661e97589ULL, 0x50ad7eb72f8263f6ULL, 0xac1e5b806383136ULL, 0x7ad016edc5d46716ULL, 0x2670c24f6aa83bf3ULL, 0x5fba444adf42b37fULL, 0xaf80796d3bc4685cULL, 0x434b610b1631e941ULL, 0x8000000000000081ULL, 0xffffffffffffffffULL, 0x7fffffffffffff80ULL, 0x123456789abcdef0ULL};
static const unsigned long long tB_u16[42]={0x8000000000000001ULL, 0x7fffULL, 0x8000000000000005ULL, 0xf7a75ed34fe53a09ULL, 0x50ad7eb72f8263f6ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffULL, 0x8000000000000005ULL, 0xf7a75ed34fe53a09ULL, 0x50ad7eb72f8263f6ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffULL, 0x8000000000000005ULL, 0xf7a75ed34fe53a09ULL, 0x50ad7eb72f8263f6ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffULL, 0x8000000000000005ULL, 0xf7a75ed34fe53a09ULL, 0x50ad7eb72f8263f6ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffULL, 0x8000000000000005ULL, 0xf7a75ed34fe53a09ULL, 0x50ad7eb72f8263f6ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffULL, 0x8000000000000005ULL, 0xf7a75ed34fe53a09ULL, 0x50ad7eb72f8263f6ULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fffULL, 0x8000000000000005ULL, 0xf7a75ed34fe53a09ULL, 0x50ad7eb72f8263f6ULL, 0x8000000000000081ULL};
ap_word A_u16[42],B_u16[42];
ap_word R_add_u16[42];
ap_word R_sub_u16[42];
ap_word R_mul_u16[42];
ap_word R_div_u16[42];
static const int sf_u16[42]={0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41};
ap_word R_or_u16[42];
ap_word R_and_u16[42];
ap_word R_xor_u16[42];
ap_word R_nor_u16[42];
ap_word R_nand_u16[42];
ap_word R_xnor_u16[42];
ap_word R_shl_u16[42];
ap_word R_shr_u16[42];
ap_word R_addi_u16[42];
ap_word R_addi2_u16[42];ap_word R_addi3_u16[42];ap_word R_addi4_u16[42];
int main(void){
 for(int i=0;i<42;i++){A_u16[i]=(ap_word)tA_u16[i];B_u16[i]=(ap_word)tB_u16[i];}
 for(int i=0;i<42;i++){R_add_u16[i]=ap_add_u16(A_u16[i],B_u16[i]);}
 for(int i=0;i<42;i++){R_sub_u16[i]=ap_sub_u16(A_u16[i],B_u16[i]);}
 for(int i=0;i<42;i++){R_mul_u16[i]=ap_mul_u16(A_u16[i],B_u16[i]);}
 for(int k=0;k<42;k++){int i=sf_u16[k];R_div_u16[i]=ap_div_u16(A_u16[i],B_u16[i]);}
 for(int i=0;i<42;i++){R_or_u16[i]=ap_or_u16(A_u16[i],B_u16[i]);}
 for(int i=0;i<42;i++){R_and_u16[i]=ap_and_u16(A_u16[i],B_u16[i]);}
 for(int i=0;i<42;i++){R_xor_u16[i]=ap_xor_u16(A_u16[i],B_u16[i]);}
 for(int i=0;i<42;i++){R_nor_u16[i]=ap_nor_u16(A_u16[i],B_u16[i]);}
 for(int i=0;i<42;i++){R_nand_u16[i]=ap_nand_u16(A_u16[i],B_u16[i]);}
 for(int i=0;i<42;i++){R_xnor_u16[i]=ap_xnor_u16(A_u16[i],B_u16[i]);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_u16[i])%64ULL); R_shl_u16[i]=ap_shl_u16(A_u16[i],s);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_u16[i])%64ULL); R_shr_u16[i]=ap_shr_u16(A_u16[i],s);}
 for(int i=0;i<42;i++){R_addi_u16[i]=ap_addi_u16(A_u16[i],1);R_addi2_u16[i]=ap_addi_u16(A_u16[i],-1);R_addi3_u16[i]=ap_addi_u16(A_u16[i],100);R_addi4_u16[i]=ap_addi_u16(A_u16[i],-77);}
 return 0;}
