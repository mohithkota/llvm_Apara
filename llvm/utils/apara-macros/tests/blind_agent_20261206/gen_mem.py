import random
rnd=random.Random(300)
M=(1<<64)-1
def tab(name,vs): return 'static const unsigned long long %s[%d]={%s};\n'%(name,len(vs),', '.join('0x%xULL'%v for v in vs))
W=[('i8',1),('i16',2),('i32',4),('i64',8),('u8',1),('u16',2),('u32',4),('u64',8)]
def head(extra=''):
    seedw=[0x8081828384858687,0xffffffffffffffff,0x0001000200030004,0x7f80ff00fe01807f]+[rnd.getrandbits(64) for _ in range(28)]
    return '#include <apara_c.h>\n'+tab('cS',seedw)+'unsigned char buf[256];\nunsigned char buf2[256];\n', ' for(int i=0;i<32;i++){ap_st_u64(buf+8*i,(ap_word)cS[i]);ap_st_u64(buf2+8*i,0);}\n'
# mem1: loads fixed & variable index
g,b=head()
for t,s in W:
    n=256//s
    g+='ap_word LF_%s[8],LV_%s[40];\n'%(t,t)
    for k in range(8):
        off=(k*37%(256//s))*s
        b+=' LF_%s[%d]=ap_ld_%s(buf+%d);\n'%(t,k,t,off)
    g+='static const unsigned cIx_%s[40]={%s};\n'%(t,','.join(str(rnd.randrange(256//s)) for _ in range(40)))
    b+=' for(int i=0;i<40;i++){LV_%s[i]=ap_ld_%s(buf+cIx_%s[i]*%d);}\n'%(t,t,t,s)
open('mem_ld.c','w').write(g+'int main(void){\n'+b+' return 0;}\n')
# mem2: stores then cross-width loads
g,b=head()
for t,s in W:
    g+='ap_word SV_%s[16];\n'%t
    vals=[rnd.getrandbits(64) for _ in range(16)]
    g+=tab('cV_'+t,vals)+'static const unsigned cO_%s[16]={%s};\n'%(t,','.join(str(rnd.randrange(256//s)) for _ in range(16)))
    b+=' for(int i=0;i<16;i++){ap_st_%s(buf2+cO_%s[i]*%d,(ap_word)cV_%s[i]);}\n'%(t,t,s,t)
    # reload with all other widths at same offset
    for t2,s2 in W:
        if s2<=s:
            g+='ap_word X_%s_%s[16];\n'%(t,t2)
            b+=' for(int i=0;i<16;i++){X_%s_%s[i]=ap_ld_%s(buf2+cO_%s[i]*%d);}\n'%(t,t2,t2,t,s)
    # overlapping: store at fixed offset small then big, interleaved
    b+=' ap_st_u8(buf2+1,0x11);ap_st_u16(buf2+2,0x2233);ap_st_u32(buf2+4,0x44556677);SV_%s[0]=ap_ld_u64(buf2);SV_%s[1]=ap_ld_i16(buf2+2);\n'%(t,t)
open('mem_st.c','w').write(g+'int main(void){\n'+b+' return 0;}\n')
# mem3: ldpi
g,b=head()
for t,s in W:
    for kk in (1,2):
        g+='ap_word P_%s_%d[10];long long ixf_%s_%d;\n'%(t,kk,t,kk)
        b+=' {long long ix=0; for(int i=0;i<10;i++){P_%s_%d[i]=ap_ldpi_%s(buf,&ix,%d);} ixf_%s_%d=ix;}\n'%(t,kk,t,kk,t,kk)
    g+='ap_word Pn_%s[10];long long ixn_%s;\n'%(t,t)
    b+=' {long long ix=120; for(int i=0;i<10;i++){Pn_%s[i]=ap_ldpi_%s(buf,&ix,-1);} ixn_%s=ix;}\n'%(t,t,t)
open('mem_pi.c','w').write(g+'int main(void){\n'+b+' return 0;}\n')
# mem4: be loads, u128, u256
g,b=head()
g+='ap_word BE64[8],BE32[16];ap_word V128[16],V256[16];\n'
b+=' for(int i=0;i<8;i++){BE64[i]=ap_ld_be64(buf+i*8);}\n for(int i=0;i<16;i++){BE32[i]=ap_ld_be32(buf+i*4);}\n'
b+=' for(int i=0;i<4;i++){ap_u128 v=ap_ld_u128(buf+i*16);V128[2*i]=v[0];V128[2*i+1]=v[1];ap_st_u128(buf2+(3-i)*16,v);}\n'
b+=' for(int i=0;i<3;i++){ap_u256 v=ap_ld_u256(buf+i*32);V256[4*i]=v[0];V256[4*i+1]=v[1];V256[4*i+2]=v[2];V256[4*i+3]=v[3];ap_st_u256(buf2+(2-i)*32+32,v);}\n'
open('mem_vec.c','w').write(g+'int main(void){\n'+b+' return 0;}\n')
