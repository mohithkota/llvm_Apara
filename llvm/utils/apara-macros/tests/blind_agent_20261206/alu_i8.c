#include <apara_c.h>
static const unsigned long long tA_i8[42]={0x0ULL, 0x8000000000000000ULL, 0x1ULL, 0x8000000000000001ULL, 0x2ULL, 0x8000000000000002ULL, 0x3ULL, 0x8000000000000003ULL, 0xffULL, 0x80000000000000ffULL, 0x7fULL, 0x800000000000007fULL, 0x80ULL, 0x8000000000000080ULL, 0xfeULL, 0x80000000000000feULL, 0x5ULL, 0x8000000000000005ULL, 0x7ULL, 0x8000000000000007ULL, 0x55ULL, 0x8000000000000055ULL, 0xaaULL, 0x80000000000000aaULL, 0xa4d27bdcf4bb99f4ULL, 0x7219d30e7a269fd9ULL, 0xe341245c6e433715ULL, 0x1822ffbc6887782bULL, 0xe207f8da94e3e8abULL, 0x53f8dd9b1f282e40ULL, 0xc9c9500925e4749bULL, 0xed9235288bc781aeULL, 0xbe8049a372db8f6eULL, 0x38f519b91751dacdULL, 0xb94fa82523e86feULL, 0x8acd128b4f2fc15fULL, 0xab6cce80877b6f71ULL, 0xfc044a09325626e6ULL, 0x8000000000000081ULL, 0xffffffffffffffffULL, 0x7fffffffffffff80ULL, 0x123456789abcdef0ULL};
static const unsigned long long tB_i8[42]={0x8000000000000001ULL, 0x7fULL, 0x8000000000000005ULL, 0xa4d27bdcf4bb99f4ULL, 0xed9235288bc781aeULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fULL, 0x8000000000000005ULL, 0xa4d27bdcf4bb99f4ULL, 0xed9235288bc781aeULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fULL, 0x8000000000000005ULL, 0xa4d27bdcf4bb99f4ULL, 0xed9235288bc781aeULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fULL, 0x8000000000000005ULL, 0xa4d27bdcf4bb99f4ULL, 0xed9235288bc781aeULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fULL, 0x8000000000000005ULL, 0xa4d27bdcf4bb99f4ULL, 0xed9235288bc781aeULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fULL, 0x8000000000000005ULL, 0xa4d27bdcf4bb99f4ULL, 0xed9235288bc781aeULL, 0x8000000000000081ULL, 0x8000000000000001ULL, 0x7fULL, 0x8000000000000005ULL, 0xa4d27bdcf4bb99f4ULL, 0xed9235288bc781aeULL, 0x8000000000000081ULL};
ap_word A_i8[42],B_i8[42];
ap_word R_add_i8[42];
ap_word R_sub_i8[42];
ap_word R_mul_i8[42];
ap_word R_div_i8[42];
static const int sf_i8[42]={0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41};
ap_word R_or_i8[42];
ap_word R_and_i8[42];
ap_word R_xor_i8[42];
ap_word R_nor_i8[42];
ap_word R_nand_i8[42];
ap_word R_xnor_i8[42];
ap_word R_shl_i8[42];
ap_word R_shr_i8[42];
ap_word R_addi_i8[42];
ap_word R_addi2_i8[42];ap_word R_addi3_i8[42];ap_word R_addi4_i8[42];
int main(void){
 for(int i=0;i<42;i++){A_i8[i]=(ap_word)tA_i8[i];B_i8[i]=(ap_word)tB_i8[i];}
 for(int i=0;i<42;i++){R_add_i8[i]=ap_add_i8(A_i8[i],B_i8[i]);}
 for(int i=0;i<42;i++){R_sub_i8[i]=ap_sub_i8(A_i8[i],B_i8[i]);}
 for(int i=0;i<42;i++){R_mul_i8[i]=ap_mul_i8(A_i8[i],B_i8[i]);}
 for(int k=0;k<42;k++){int i=sf_i8[k];R_div_i8[i]=ap_div_i8(A_i8[i],B_i8[i]);}
 for(int i=0;i<42;i++){R_or_i8[i]=ap_or_i8(A_i8[i],B_i8[i]);}
 for(int i=0;i<42;i++){R_and_i8[i]=ap_and_i8(A_i8[i],B_i8[i]);}
 for(int i=0;i<42;i++){R_xor_i8[i]=ap_xor_i8(A_i8[i],B_i8[i]);}
 for(int i=0;i<42;i++){R_nor_i8[i]=ap_nor_i8(A_i8[i],B_i8[i]);}
 for(int i=0;i<42;i++){R_nand_i8[i]=ap_nand_i8(A_i8[i],B_i8[i]);}
 for(int i=0;i<42;i++){R_xnor_i8[i]=ap_xnor_i8(A_i8[i],B_i8[i]);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_i8[i])%64ULL); R_shl_i8[i]=ap_shl_i8(A_i8[i],s);}
 for(int i=0;i<42;i++){ap_word s=(ap_word)(((unsigned long long)B_i8[i])%64ULL); R_shr_i8[i]=ap_shr_i8(A_i8[i],s);}
 for(int i=0;i<42;i++){R_addi_i8[i]=ap_addi_i8(A_i8[i],1);R_addi2_i8[i]=ap_addi_i8(A_i8[i],-1);R_addi3_i8[i]=ap_addi_i8(A_i8[i],100);R_addi4_i8[i]=ap_addi_i8(A_i8[i],-77);}
 return 0;}
