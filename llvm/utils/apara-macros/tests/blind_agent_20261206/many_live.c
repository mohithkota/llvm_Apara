#include <apara_c.h>
static const unsigned long long cA[32]={0x8000000000000081ULL,0xffffffffffffffffULL,0x0123456789abcdefULL,3,1,0x7fffffffffffffffULL,0xdeadbeefcafebabeULL,0x00000000ffffffffULL,0xffffffff00000000ULL,0x8000000080000000ULL,0x1234,0xf0f0f0f0f0f0f0f0ULL,7,9,0x4000000000000000ULL,0x55aa55aa55aa55aaULL,
0x1111111111111111ULL,0x2222222222222222ULL,0x3333333333333333ULL,0x4444444444444444ULL,0x5555555555555555ULL,0x6666666666666666ULL,0x7777777777777777ULL,0x8888888888888888ULL,0x9999999999999999ULL,0xaaaaaaaaaaaaaaaaULL,0xbbbbbbbbbbbbbbbbULL,0xccccccccccccccccULL,0xddddddddddddddddULL,0xeeeeeeeeeeeeeeeeULL,0xfedcba9876543210ULL,0x0f1e2d3c4b5a6978ULL};
unsigned char mem[256];
ap_word R[40],T[8];
int main(void){
 for(int i=0;i<32;i++) ap_st_u64(mem+8*i,(ap_word)cA[i]);
 ap_u256 v0=ap_ld_u256(mem),v1=ap_ld_u256(mem+32),v2=ap_ld_u256(mem+64),v3=ap_ld_u256(mem+96),v4=ap_ld_u256(mem+128),v5=ap_ld_u256(mem+160),v6=ap_ld_u256(mem+192),v7=ap_ld_u256(mem+224);
 ap_u128 h0=ap_ld_u128(mem+16),h1=ap_ld_u128(mem+48),h2=ap_ld_u128(mem+80);
 ap_word acc=0;
 for(int it=0;it<6;it++){
   ap_u256 n0={ap_vadd_vi16(v0[0],v7[3]),ap_vmul_vu8(v1[1],v6[2]),ap_dot_acc_vi8(v2[2],v5[1],v4[0]),ap_xor_u64(v3[3],acc)};
   ap_u256 n1={ap_vsub_vi32(v1[0],v0[3]),ap_add_i16(v2[1],v1[2]),ap_dot_vu16(v3[2],v2[3]),ap_vreduce_add_vi8(v4[3])};
   ap_u256 n2={ap_add_u32(v5[0],v4[1]),ap_vadd_vu32(v6[1],v5[2]),ap_nand_i32(v7[2],v6[3]),ap_abs_vi16(v0[3])};
   ap_u256 n3={ap_sub_i64(v4[0],v3[1]),ap_vmul_vi16(v5[1],v4[2]),ap_or_u8(v6[2],v5[3]),ap_nor_i8(v7[3],v7[0])};
   ap_u256 n4=v7,n5=v6,n6=v5,n7=v4;
   acc=ap_add_u64(acc,ap_add_u64(h0[0],ap_add_u64(h1[1],h2[0])));
   h0=ap_ld_u128(mem+((it*16+16)%256)); h1=(ap_u128){h0[1],ap_dot_vi16(h0[0],acc)}; h2=(ap_u128){ap_cast_i64_from_i8(h1[0]),ap_cast_u32_from_i16(h1[1])};
   v0=n0;v1=n1;v2=n2;v3=n3; v4=n4;v5=n5;v6=n6;v7=n7;
   R[it]=acc;
 }
 ap_u256 all[8]={v0,v1,v2,v3,v4,v5,v6,v7};
 for(int i=0;i<8;i++) for(int j=0;j<4;j++) if(i*4+j+6<40) R[i*4+j+6]=all[i][j];
 T[0]=h0[0];T[1]=h0[1];T[2]=h1[0];T[3]=h1[1];T[4]=h2[0];T[5]=h2[1];T[6]=acc;
 return 0;}
