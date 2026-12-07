#include <apara_c.h>
static const unsigned long long cS[32]={0x8081828384858687ULL, 0xffffffffffffffffULL, 0x1000200030004ULL, 0x7f80ff00fe01807fULL, 0xcce393cc3ce4db0fULL, 0xc046d1ccbb06c925ULL, 0x3382cad18b2aef4ULL, 0xf2d76eb8547a95e7ULL, 0x9ad2621bb2b3c831ULL, 0x3d1b6057ba7e4128ULL, 0xfb51755149248236ULL, 0xd2d09617e148d31cULL, 0x6634d6d6dda4dae7ULL, 0xc98a6d05f5b06c5bULL, 0xa10c18a40e022f80ULL, 0x68b09812f96e0dfeULL, 0x4e6c8bd2589ebbddULL, 0x604db6a3ed5ab4e3ULL, 0xe5853fa24cef76c5ULL, 0xe5a42a99c742ba72ULL, 0xc4c59f7772337406ULL, 0x5b0b1a6f0b1ed2b1ULL, 0x63c2218fe9dcbacbULL, 0x24d9c5cb737ab80eULL, 0x9f5b563d89a35a0bULL, 0xfb8b49415fc6330fULL, 0xa579277c3ea4e555ULL, 0xac15a05669f2a345ULL, 0x4534b60c7916000fULL, 0x62f9bf2ce9281f30ULL, 0x9e1cfdfc1c7ff81fULL, 0xdb10229cbcdad82ULL};
unsigned char buf[256];
unsigned char buf2[256];
ap_word SV_i8[16];
static const unsigned long long cV_i8[16]={0xcea72f418896b8e9ULL, 0x7c98b30c67ef2d38ULL, 0x644121180999eb3eULL, 0x8a91a215ba1c97afULL, 0xcb1de76ca3810cc9ULL, 0xb5abd2e9b93904b3ULL, 0xaa78dd9a463a1afaULL, 0x1cbe1b4b84bad952ULL, 0xe49a7c6cdaf1148aULL, 0x77e13afc36d2cdc0ULL, 0x7e6c8008d2c84eafULL, 0x392d79f33f666c60ULL, 0x556647bbfeac36f9ULL, 0xbd7cd3b48cb1ad86ULL, 0x967a3894832bcfd5ULL, 0x397af3c329b06fc2ULL};
static const unsigned cO_i8[16]={1,69,218,11,99,29,98,246,8,137,7,161,140,218,103,144};
ap_word X_i8_i8[16];
ap_word X_i8_u8[16];
ap_word SV_i16[16];
static const unsigned long long cV_i16[16]={0x65e44d3e48f45571ULL, 0x2b1fc9df71b05392ULL, 0x3683fd2fe180ea23ULL, 0xa33a31e09810db8ULL, 0xefd278e165d0841fULL, 0x1c6c89d44ec7edf8ULL, 0xba1cbb8752f324aaULL, 0x7f61f8a8bb493fa9ULL, 0xbeb72c1333c310d2ULL, 0x72e4ace194cd4f3bULL, 0xc4639c1af02ac663ULL, 0x7bdbf435b40b553ULL, 0xa389088a0f68e899ULL, 0x6695a04e8f8413c6ULL, 0x8df5a4754bad333fULL, 0x52daf263bd744f69ULL};
static const unsigned cO_i16[16]={101,114,74,68,96,30,34,37,74,64,117,47,38,121,19,80};
ap_word X_i16_i8[16];
ap_word X_i16_i16[16];
ap_word X_i16_u8[16];
ap_word X_i16_u16[16];
ap_word SV_i32[16];
static const unsigned long long cV_i32[16]={0xc2534da763606a3cULL, 0x8c1a78e4dbb173c1ULL, 0xcbcaeccfe1257cfbULL, 0x135da9cddd0be79fULL, 0xacf0cb9167b9a0f4ULL, 0xffeea948e2382136ULL, 0x86d49e71802f532fULL, 0x3f785f7a25eb42f7ULL, 0x76029373421017aULL, 0x37a6ecbe18c42431ULL, 0x88e00a9e82124c41ULL, 0x9e04bf47b828c738ULL, 0xf74ca0ec168bf1d6ULL, 0x41eb50368f540895ULL, 0xae7a2192bde47c5eULL, 0xeddf6380c97021c2ULL};
static const unsigned cO_i32[16]={40,59,35,49,51,39,52,16,30,19,18,22,59,45,41,27};
ap_word X_i32_i8[16];
ap_word X_i32_i16[16];
ap_word X_i32_i32[16];
ap_word X_i32_u8[16];
ap_word X_i32_u16[16];
ap_word X_i32_u32[16];
ap_word SV_i64[16];
static const unsigned long long cV_i64[16]={0x86dcb02bc95cb051ULL, 0xf6593a3174b763bfULL, 0x5b6bbce4bd871474ULL, 0x911cc21a0d0b3b1bULL, 0x3662eb3d28a31f98ULL, 0xaa19bf9ba9c6e202ULL, 0xb3d0f07be2730b37ULL, 0x4787b6e2b32de51fULL, 0xbec71290c58aa630ULL, 0x54175225e662827aULL, 0xd38d5fcc727599b0ULL, 0xea3498b53afae023ULL, 0xe1cbca1aba83247cULL, 0x9ec68337d51b27c9ULL, 0x895eb977b5e4d79bULL, 0x2a5f164351478586ULL};
static const unsigned cO_i64[16]={19,5,1,13,2,3,14,6,4,2,4,9,6,9,14,26};
ap_word X_i64_i8[16];
ap_word X_i64_i16[16];
ap_word X_i64_i32[16];
ap_word X_i64_i64[16];
ap_word X_i64_u8[16];
ap_word X_i64_u16[16];
ap_word X_i64_u32[16];
ap_word X_i64_u64[16];
ap_word SV_u8[16];
static const unsigned long long cV_u8[16]={0x8b27f787d3a35d9dULL, 0x9bf3735ae446ffb4ULL, 0xd4cb3500e8a7fd5cULL, 0xa244fbebf003663aULL, 0x1b61000c99331927ULL, 0xab08f88c4230f94cULL, 0x4e9b05e7f932839bULL, 0x6e680fb6c46c7701ULL, 0xe59f8b6412bf7750ULL, 0xa507d6ba7eb68babULL, 0xe6e71aa5d954eb99ULL, 0xbef39e362840114bULL, 0x96fcb7ff84e1bc19ULL, 0x33f58049d763da47ULL, 0xf8e74ec8efdd0b55ULL, 0x94d79cd6800f165fULL};
static const unsigned cO_u8[16]={241,77,242,43,232,19,241,37,101,175,155,238,220,134,53,202};
ap_word X_u8_i8[16];
ap_word X_u8_u8[16];
ap_word SV_u16[16];
static const unsigned long long cV_u16[16]={0x845db6918a7d010fULL, 0xe52bc32a771ce3c9ULL, 0xb5bd83dd3db782aaULL, 0x881ff1c4921dff72ULL, 0x2bb59fc41ca864abULL, 0xc8acf837c3140f0ULL, 0x972c0177a6ec0b40ULL, 0x23626ee72718cd82ULL, 0xdf0dbdd2e065e796ULL, 0x2a091c7d3a54da76ULL, 0xc7616ee7d1b478b9ULL, 0x7144947f1980e982ULL, 0x2c3edc5c6727942ULL, 0xfadd76879012fdceULL, 0xfe601cad7068f021ULL, 0x850ea4d064828c8cULL};
static const unsigned cO_u16[16]={27,93,91,100,62,106,64,115,35,16,58,117,32,33,127,91};
ap_word X_u16_i8[16];
ap_word X_u16_i16[16];
ap_word X_u16_u8[16];
ap_word X_u16_u16[16];
ap_word SV_u32[16];
static const unsigned long long cV_u32[16]={0x68ca7b7ec414e771ULL, 0x939638eab1d7aa3eULL, 0xb2295288f98505a1ULL, 0x7b14e381260d5dd0ULL, 0x920df12ba885ddecULL, 0xf7dabd60e3a88cb0ULL, 0x84743e273f9fbd6dULL, 0xec828daf9fe13a43ULL, 0xab0a7a7cfd6f455dULL, 0x5bd9b85fd51a5eeULL, 0x9094a983be6fbfe1ULL, 0xd1ed948841f98f6aULL, 0xbea841e0f470c4f0ULL, 0x4cee80aee8e1809fULL, 0x54610b1bb0c247d3ULL, 0x617bd255a3a5c714ULL};
static const unsigned cO_u32[16]={37,9,56,32,61,25,58,28,6,5,28,17,49,38,45,43};
ap_word X_u32_i8[16];
ap_word X_u32_i16[16];
ap_word X_u32_i32[16];
ap_word X_u32_u8[16];
ap_word X_u32_u16[16];
ap_word X_u32_u32[16];
ap_word SV_u64[16];
static const unsigned long long cV_u64[16]={0x91a6cd496673c912ULL, 0xcd788cd395c7af46ULL, 0xe44b5a314210c210ULL, 0xf4e7253b28565e5dULL, 0x43c8a658e9e83d84ULL, 0xad0f90e9e2a63756ULL, 0x9e42e5b861146f76ULL, 0xf0bec65a7d868af2ULL, 0x5976a1efcc97fc52ULL, 0xc294b2792f4a7c57ULL, 0xdb9b23a36ec5e640ULL, 0xf389c448cb2c20c6ULL, 0xd0ec0dbf6514f5c7ULL, 0x839c8b60bf4d1182ULL, 0xc7cc1f63c74369c8ULL, 0x17b606abacfdd3cdULL};
static const unsigned cO_u64[16]={8,0,22,11,15,3,0,14,17,11,3,5,7,6,11,8};
ap_word X_u64_i8[16];
ap_word X_u64_i16[16];
ap_word X_u64_i32[16];
ap_word X_u64_i64[16];
ap_word X_u64_u8[16];
ap_word X_u64_u16[16];
ap_word X_u64_u32[16];
ap_word X_u64_u64[16];
int main(void){
 for(int i=0;i<32;i++){ap_st_u64(buf+8*i,(ap_word)cS[i]);ap_st_u64(buf2+8*i,0);}
 for(int i=0;i<16;i++){ap_st_i8(buf2+cO_i8[i]*1,(ap_word)cV_i8[i]);}
 for(int i=0;i<16;i++){X_i8_i8[i]=ap_ld_i8(buf2+cO_i8[i]*1);}
 for(int i=0;i<16;i++){X_i8_u8[i]=ap_ld_u8(buf2+cO_i8[i]*1);}
 ap_st_u8(buf2+1,0x11);ap_st_u16(buf2+2,0x2233);ap_st_u32(buf2+4,0x44556677);SV_i8[0]=ap_ld_u64(buf2);SV_i8[1]=ap_ld_i16(buf2+2);
 for(int i=0;i<16;i++){ap_st_i16(buf2+cO_i16[i]*2,(ap_word)cV_i16[i]);}
 for(int i=0;i<16;i++){X_i16_i8[i]=ap_ld_i8(buf2+cO_i16[i]*2);}
 for(int i=0;i<16;i++){X_i16_i16[i]=ap_ld_i16(buf2+cO_i16[i]*2);}
 for(int i=0;i<16;i++){X_i16_u8[i]=ap_ld_u8(buf2+cO_i16[i]*2);}
 for(int i=0;i<16;i++){X_i16_u16[i]=ap_ld_u16(buf2+cO_i16[i]*2);}
 ap_st_u8(buf2+1,0x11);ap_st_u16(buf2+2,0x2233);ap_st_u32(buf2+4,0x44556677);SV_i16[0]=ap_ld_u64(buf2);SV_i16[1]=ap_ld_i16(buf2+2);
 for(int i=0;i<16;i++){ap_st_i32(buf2+cO_i32[i]*4,(ap_word)cV_i32[i]);}
 for(int i=0;i<16;i++){X_i32_i8[i]=ap_ld_i8(buf2+cO_i32[i]*4);}
 for(int i=0;i<16;i++){X_i32_i16[i]=ap_ld_i16(buf2+cO_i32[i]*4);}
 for(int i=0;i<16;i++){X_i32_i32[i]=ap_ld_i32(buf2+cO_i32[i]*4);}
 for(int i=0;i<16;i++){X_i32_u8[i]=ap_ld_u8(buf2+cO_i32[i]*4);}
 for(int i=0;i<16;i++){X_i32_u16[i]=ap_ld_u16(buf2+cO_i32[i]*4);}
 for(int i=0;i<16;i++){X_i32_u32[i]=ap_ld_u32(buf2+cO_i32[i]*4);}
 ap_st_u8(buf2+1,0x11);ap_st_u16(buf2+2,0x2233);ap_st_u32(buf2+4,0x44556677);SV_i32[0]=ap_ld_u64(buf2);SV_i32[1]=ap_ld_i16(buf2+2);
 for(int i=0;i<16;i++){ap_st_i64(buf2+cO_i64[i]*8,(ap_word)cV_i64[i]);}
 for(int i=0;i<16;i++){X_i64_i8[i]=ap_ld_i8(buf2+cO_i64[i]*8);}
 for(int i=0;i<16;i++){X_i64_i16[i]=ap_ld_i16(buf2+cO_i64[i]*8);}
 for(int i=0;i<16;i++){X_i64_i32[i]=ap_ld_i32(buf2+cO_i64[i]*8);}
 for(int i=0;i<16;i++){X_i64_i64[i]=ap_ld_i64(buf2+cO_i64[i]*8);}
 for(int i=0;i<16;i++){X_i64_u8[i]=ap_ld_u8(buf2+cO_i64[i]*8);}
 for(int i=0;i<16;i++){X_i64_u16[i]=ap_ld_u16(buf2+cO_i64[i]*8);}
 for(int i=0;i<16;i++){X_i64_u32[i]=ap_ld_u32(buf2+cO_i64[i]*8);}
 for(int i=0;i<16;i++){X_i64_u64[i]=ap_ld_u64(buf2+cO_i64[i]*8);}
 ap_st_u8(buf2+1,0x11);ap_st_u16(buf2+2,0x2233);ap_st_u32(buf2+4,0x44556677);SV_i64[0]=ap_ld_u64(buf2);SV_i64[1]=ap_ld_i16(buf2+2);
 for(int i=0;i<16;i++){ap_st_u8(buf2+cO_u8[i]*1,(ap_word)cV_u8[i]);}
 for(int i=0;i<16;i++){X_u8_i8[i]=ap_ld_i8(buf2+cO_u8[i]*1);}
 for(int i=0;i<16;i++){X_u8_u8[i]=ap_ld_u8(buf2+cO_u8[i]*1);}
 ap_st_u8(buf2+1,0x11);ap_st_u16(buf2+2,0x2233);ap_st_u32(buf2+4,0x44556677);SV_u8[0]=ap_ld_u64(buf2);SV_u8[1]=ap_ld_i16(buf2+2);
 for(int i=0;i<16;i++){ap_st_u16(buf2+cO_u16[i]*2,(ap_word)cV_u16[i]);}
 for(int i=0;i<16;i++){X_u16_i8[i]=ap_ld_i8(buf2+cO_u16[i]*2);}
 for(int i=0;i<16;i++){X_u16_i16[i]=ap_ld_i16(buf2+cO_u16[i]*2);}
 for(int i=0;i<16;i++){X_u16_u8[i]=ap_ld_u8(buf2+cO_u16[i]*2);}
 for(int i=0;i<16;i++){X_u16_u16[i]=ap_ld_u16(buf2+cO_u16[i]*2);}
 ap_st_u8(buf2+1,0x11);ap_st_u16(buf2+2,0x2233);ap_st_u32(buf2+4,0x44556677);SV_u16[0]=ap_ld_u64(buf2);SV_u16[1]=ap_ld_i16(buf2+2);
 for(int i=0;i<16;i++){ap_st_u32(buf2+cO_u32[i]*4,(ap_word)cV_u32[i]);}
 for(int i=0;i<16;i++){X_u32_i8[i]=ap_ld_i8(buf2+cO_u32[i]*4);}
 for(int i=0;i<16;i++){X_u32_i16[i]=ap_ld_i16(buf2+cO_u32[i]*4);}
 for(int i=0;i<16;i++){X_u32_i32[i]=ap_ld_i32(buf2+cO_u32[i]*4);}
 for(int i=0;i<16;i++){X_u32_u8[i]=ap_ld_u8(buf2+cO_u32[i]*4);}
 for(int i=0;i<16;i++){X_u32_u16[i]=ap_ld_u16(buf2+cO_u32[i]*4);}
 for(int i=0;i<16;i++){X_u32_u32[i]=ap_ld_u32(buf2+cO_u32[i]*4);}
 ap_st_u8(buf2+1,0x11);ap_st_u16(buf2+2,0x2233);ap_st_u32(buf2+4,0x44556677);SV_u32[0]=ap_ld_u64(buf2);SV_u32[1]=ap_ld_i16(buf2+2);
 for(int i=0;i<16;i++){ap_st_u64(buf2+cO_u64[i]*8,(ap_word)cV_u64[i]);}
 for(int i=0;i<16;i++){X_u64_i8[i]=ap_ld_i8(buf2+cO_u64[i]*8);}
 for(int i=0;i<16;i++){X_u64_i16[i]=ap_ld_i16(buf2+cO_u64[i]*8);}
 for(int i=0;i<16;i++){X_u64_i32[i]=ap_ld_i32(buf2+cO_u64[i]*8);}
 for(int i=0;i<16;i++){X_u64_i64[i]=ap_ld_i64(buf2+cO_u64[i]*8);}
 for(int i=0;i<16;i++){X_u64_u8[i]=ap_ld_u8(buf2+cO_u64[i]*8);}
 for(int i=0;i<16;i++){X_u64_u16[i]=ap_ld_u16(buf2+cO_u64[i]*8);}
 for(int i=0;i<16;i++){X_u64_u32[i]=ap_ld_u32(buf2+cO_u64[i]*8);}
 for(int i=0;i<16;i++){X_u64_u64[i]=ap_ld_u64(buf2+cO_u64[i]*8);}
 ap_st_u8(buf2+1,0x11);ap_st_u16(buf2+2,0x2233);ap_st_u32(buf2+4,0x44556677);SV_u64[0]=ap_ld_u64(buf2);SV_u64[1]=ap_ld_i16(buf2+2);
 return 0;}
