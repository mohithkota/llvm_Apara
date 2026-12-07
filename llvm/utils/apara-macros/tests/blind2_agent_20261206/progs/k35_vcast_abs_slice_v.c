#include <apara_c.h>
static volatile const long long IN[8]={0x0LL,0x7f80ff0001027e81LL,0x8888888888888888LL,-1LL,0x7777777777777777LL,0x0123456789abcdefLL,0xf0e1d2c3b4a59687LL,0x8000000080000000LL};
long long X[8]; long long RA[8][12]; long long RV[8][60]; long long RS[8][20]; int n=8, sh=63;
int main(void){ for(int i=0;i<8;i++) X[i]=IN[i];
  for(int i=0;i<n;i++){ ap_word a=X[i], b=X[(i+1)&7];
    RA[i][0]=ap_abs_vi4(a);
    RA[i][1]=ap_abs_vi8(a);
    RA[i][2]=ap_abs_vi16(a);
    RA[i][3]=ap_abs_vi32(a);
    RA[i][4]=ap_abs_vu4(a);
    RA[i][5]=ap_abs_vu8(a);
    RA[i][6]=ap_abs_vu16(a);
    RA[i][7]=ap_abs_vu32(a);
    RA[i][8]=ap_abs_u4(a);
    RA[i][9]=ap_abs_u8(a);
    RA[i][10]=ap_abs_u16(a);
    RA[i][11]=ap_abs_u32(a);
    { ap_u128 w=ap_vcast_vi8_from_vi4(a); RV[i][0]=w[0]; RV[i][1]=w[1]; }
    { ap_u128 w=ap_vcast_vi8_from_vu4(a); RV[i][2]=w[0]; RV[i][3]=w[1]; }
    { ap_u128 w=ap_vcast_vu8_from_vi4(a); RV[i][4]=w[0]; RV[i][5]=w[1]; }
    { ap_u128 w=ap_vcast_vu8_from_vu4(a); RV[i][6]=w[0]; RV[i][7]=w[1]; }
    { ap_u128 w=ap_vcast_vi16_from_vi8(a); RV[i][8]=w[0]; RV[i][9]=w[1]; }
    { ap_u128 w=ap_vcast_vu16_from_vu8(a); RV[i][10]=w[0]; RV[i][11]=w[1]; }
    { ap_u128 w=ap_vcast_vi32_from_vi16(a); RV[i][12]=w[0]; RV[i][13]=w[1]; }
    { ap_u128 w=ap_vcast_vu32_from_vu16(a); RV[i][14]=w[0]; RV[i][15]=w[1]; }
    { ap_u128 w=ap_vcast_vi16_from_vu8(a); RV[i][16]=w[0]; RV[i][17]=w[1]; }
    { ap_u128 w=ap_vcast_vu32_from_vi16(a); RV[i][18]=w[0]; RV[i][19]=w[1]; }
    RV[i][20]=ap_vcast_vi4_from_vi8(a,b);
    RV[i][21]=ap_vcast_vu4_from_vu8(a,b);
    RV[i][22]=ap_vcast_vi4_from_vu8(a,b);
    RV[i][23]=ap_vcast_vi8_from_vi16(a,b);
    RV[i][24]=ap_vcast_vu8_from_vu16(a,b);
    RV[i][25]=ap_vcast_vi16_from_vi32(a,b);
    RV[i][26]=ap_vcast_vu16_from_vu32(a,b);
    RV[i][27]=ap_vcast_vu8_from_vi16(a,b);
    RV[i][28]=ap_vcast_vi4_from_vu4(a);
    RV[i][29]=ap_vcast_vu4_from_vi4(a);
    RV[i][30]=ap_vcast_vi8_from_vu8(a);
    RV[i][31]=ap_vcast_vu16_from_vi16(a);
    RV[i][32]=ap_vcast_vi32_from_vu32(a);
    RV[i][33]=ap_vcast_vu32_from_vi32(a);
    RS[i][0]=ap_slice(a,63,0); RS[i][1]=ap_slice(a,63,63); RS[i][2]=ap_slice(a,0,0); RS[i][3]=ap_slice(a,62,1); RS[i][4]=ap_slice(a,31,16);
    RS[i][5]=ap_shl_i64(a,sh); RS[i][6]=ap_shr_i64(a,sh); RS[i][7]=ap_shr_u64(a,sh); RS[i][8]=ap_shl_u64(a,0); RS[i][9]=ap_shr_u32(a,0);
    RS[i][10]=ap_set(0,0xffff); RS[i][11]=ap_set(7,0xabcd); RS[i][12]=ap_set(3,1)|ap_set(4,2);
    RS[i][13]=ap_pack_64_32(a,b); RS[i][14]=ap_pack_64_32(b,a); { ap_u256 q={a,b,~a,~b}; RS[i][15]=ap_pack_64_16(q); ap_u128 p=ap_pack_128_32(q); RS[i][16]=p[0]; RS[i][17]=p[1]; }
  }
  return 0; }
