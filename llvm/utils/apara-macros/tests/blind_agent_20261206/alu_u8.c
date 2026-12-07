#include <apara_c.h>
static const unsigned long long tA_u8[42]={0x0ULL, 0x8000000000000000ULL, 0x1ULL, 0x8000000000000001ULL, 0x2ULL, 0x8000000000000002ULL, 0x3ULL, 0x8000000000000003ULL, 0xffULL, 0x80000000000000ffULL, 0x7fULL, 0x800000000000007fULL, 0x80ULL, 0x8000000000000080ULL, 0xfeULL, 0x80000000000000feULL, 0x5ULL, 0x8000000000000005ULL, 0x7ULL, 0x8000000000000007ULL, 0x55ULL, 0x8000000000000055ULL, 0xaaULL, 0x80000000000000aaULL, 0x9e0d37f2a74de452ULL, 0x5c7fd0a6a3a45065ULL, 0x2f902bd23f082412ULL, 0x31985d5d9dc9f818ULL, 0xe74ef5e8e25d940eULL, 0xa35a099950d836ULL, 0xe20b8f6b0d549b6fULL, 0x116ece1738f7d93dULL, 0xac94af0f21ddb66cULL, 0x8c105d1fb17c2390ULL, 0x9f76b5a170b33839ULL, 0xd630f1f29d0da995ULL, 0x8cda1495e60af593ULL, 0x98d190f9ebdacc0cULL, 0x8000000000000081ULL, 0xffffffffffffffffULL, 0x7fffffffffffff80ULL, 0x123456789abcdef0ULL};
static const unsigned long long tB_u8[42]={0x8000000000000001ULL, 0x7fULL, 0x8000000000000005ULL, 0x9e0d37f2a74de452ULL, 0x116ece1738f7d93dULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fULL, 0x8000000000000005ULL, 0x9e0d37f2a74de452ULL, 0x116ece1738f7d93dULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fULL, 0x8000000000000005ULL, 0x9e0d37f2a74de452ULL, 0x116ece1738f7d93dULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fULL, 0x8000000000000005ULL, 0x9e0d37f2a74de452ULL, 0x116ece1738f7d93dULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fULL, 0x8000000000000005ULL, 0x9e0d37f2a74de452ULL, 0x116ece1738f7d93dULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fULL, 0x8000000000000005ULL, 0x9e0d37f2a74de452ULL, 0x116ece1738f7d93dULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fULL, 0x8000000000000005ULL, 0x9e0d37f2a74de452ULL, 0x116ece1738f7d93dULL, 0x8000000000000081ULL};
ap_word A_u8[42],B_u8[42];
ap_word R_add_u8[42];
ap_word R_sub_u8[42];
ap_word R_mul_u8[42];
ap_word R_div_u8[42];
static const int sf_u8[42]={0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41};
ap_word R_or_u8[42];
ap_word R_and_u8[42];
ap_word R_xor_u8[42];
ap_word R_nor_u8[42];
ap_word R_nand_u8[42];
ap_word R_xnor_u8[42];
ap_word R_shl_u8[42];
ap_word R_shr_u8[42];
ap_word R_addi_u8[42];
ap_word R_addi2_u8[42];ap_word R_addi3_u8[42];ap_word R_addi4_u8[42];
int main(void){
 for(int i=0;i<42;i++){A_u8[i]=(ap_word)tA_u8[i];B_u8[i]=(ap_word)tB_u8[i];}
 for(int i=0;i<42;i++){R_add_u8[i]=ap_add_u8(A_u8[i],B_u8[i]);}
 for(int i=0;i<42;i++){R_sub_u8[i]=ap_sub_u8(A_u8[i],B_u8[i]);}
 for(int i=0;i<42;i++){R_mul_u8[i]=ap_mul_u8(A_u8[i],B_u8[i]);}
 for(int k=0;k<42;k++){int i=sf_u8[k];R_div_u8[i]=ap_div_u8(A_u8[i],B_u8[i]);}
 for(int i=0;i<42;i++){R_or_u8[i]=ap_or_u8(A_u8[i],B_u8[i]);}
 for(int i=0;i<42;i++){R_and_u8[i]=ap_and_u8(A_u8[i],B_u8[i]);}
 for(int i=0;i<42;i++){R_xor_u8[i]=ap_xor_u8(A_u8[i],B_u8[i]);}
 for(int i=0;i<42;i++){R_nor_u8[i]=ap_nor_u8(A_u8[i],B_u8[i]);}
 for(int i=0;i<42;i++){R_nand_u8[i]=ap_nand_u8(A_u8[i],B_u8[i]);}
 for(int i=0;i<42;i++){R_xnor_u8[i]=ap_xnor_u8(A_u8[i],B_u8[i]);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_u8[i])%64ULL); R_shl_u8[i]=ap_shl_u8(A_u8[i],s);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_u8[i])%64ULL); R_shr_u8[i]=ap_shr_u8(A_u8[i],s);}
 for(int i=0;i<42;i++){R_addi_u8[i]=ap_addi_u8(A_u8[i],1);R_addi2_u8[i]=ap_addi_u8(A_u8[i],-1);R_addi3_u8[i]=ap_addi_u8(A_u8[i],100);R_addi4_u8[i]=ap_addi_u8(A_u8[i],-77);}
 return 0;}
