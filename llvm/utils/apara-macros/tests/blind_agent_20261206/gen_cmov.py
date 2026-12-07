import random
from gen_alu import vals
def gen(types,seed,fname):
    rnd=random.Random(seed); glob='';body=''
    for t in types:
        U=t[0]=='u'; n=int(t[1:])
        vs=vals(n,U,rnd); N=len(vs)
        T=', '.join('0x%xULL'%v for v in vs)
        X=', '.join('0x%xULL'%rnd.getrandbits(64) for _ in vs)
        O=', '.join('0x%xULL'%rnd.getrandbits(64) for _ in vs)
        glob+='static const unsigned long long cT_%s[%d]={%s};\nstatic const unsigned long long cX_%s[%d]={%s};\nstatic const unsigned long long cO_%s[%d]={%s};\nap_word T_%s[%d],X_%s[%d],O_%s[%d];\n'%(t,N,T,t,N,X,t,N,O,t,N,t,N,t,N)
        body+=' for(int i=0;i<%d;i++){T_%s[i]=(ap_word)cT_%s[i];X_%s[i]=(ap_word)cX_%s[i];O_%s[i]=(ap_word)cO_%s[i];}\n'%(N,t,t,t,t,t,t)
        for c in ['eq','gt','lt','ge','le','ne']:
            glob+='ap_word C_%s_%s[%d];\n'%(c,t,N)
            body+=' for(int i=0;i<%d;i++){C_%s_%s[i]=ap_cmov_%s_%s(T_%s[i],X_%s[i],O_%s[i]);}\n'%(N,c,t,c,t,t,t,t)
    open(fname,'w').write('#include <apara_c.h>\n'+glob+'int main(void){\n'+body+' return 0;}\n')
T=['i4','i8','i16','i32','i64','u4','u8','u16','u32']
for k,t in enumerate(T): gen([t],100+k,'cmov_%s.c'%t)
