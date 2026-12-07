import random,sys
M64=(1<<64)-1
def ext(v,n,U):
    v&=M64
    if U or n==64: return v
    if v>>(n-1)&1: return v|(M64^((1<<n)-1))
    return v
def s64(v): v&=M64; return v-(1<<64) if v>>63 else v
def vals(n,U,rnd):
    m=(1<<n)-1
    base=[0,1,2,3,m,m>>1,(m>>1)+1,m-1,5,7,0x55&m,0xaa&m]
    out=[]
    for b in base:
        out.append(b)
        out.append(b|(0x8000000000000000>>0 if n<64 else 0))
    for _ in range(14):
        low=rnd.getrandbits(n); hi=rnd.getrandbits(64)
        out.append(((hi<<n)|low)&M64)
    out+= [0x8000000000000081,0xffffffffffffffff,0x7fffffffffffff80,0x123456789abcdef0]
    return out
def gen(types,seed,fname,ops):
    rnd=random.Random(seed)
    src='#include <apara_c.h>\n'
    body=''
    glob=''
    for t in types:
        U=t[0]=='u'; n=int(t[1:])
        vs=vals(n,U,rnd)
        pairs=[]
        for i in range(len(vs)):
            a=vs[i]; b=vs[(i*7+3)%len(vs)]
            pairs.append((a,b))
        N=len(pairs)
        A=', '.join('0x%xULL'%a for a,b in pairs); B=', '.join('0x%xULL'%b for a,b in pairs)
        glob+='static const unsigned long long tA_%s[%d]={%s};\nstatic const unsigned long long tB_%s[%d]={%s};\nap_word A_%s[%d],B_%s[%d];\n'%(t,N,A,t,N,B,t,N,t,N)
        body+=' for(int i=0;i<%d;i++){A_%s[i]=(ap_word)tA_%s[i];B_%s[i]=(ap_word)tB_%s[i];}\n'%(N,t,t,t,t)
        for op in ops:
            glob+='ap_word R_%s_%s[%d];\n'%(op,t,N)
            if op in('div','divs'):
                # division: need safe b; use separate safe B
                idx=[i for i,(a,b) in enumerate(pairs) if ext(b,n,U)!=0 and not (not U and s64(ext(b,n,U))==-1 and s64(ext(a,n,U))==-(1<<63))]
                # use mask loop: compute only on safe indices through table
                il=', '.join(map(str,idx))
                glob+='static const int sf_%s[%d]={%s};\n'%(t,len(idx),il)
                body+=' for(int k=0;k<%d;k++){int i=sf_%s[k];R_%s_%s[i]=ap_div_%s(A_%s[i],B_%s[i]);}\n'%(len(idx),t,op,t,t,t,t)
            elif op in('shl','shr'):
                lim=min(63,(1<<(n-1))-1) if not U else 63
                # replace b by small
                body+=' for(int i=0;i<%d;i++){ap_word s=(ap_word)(((unsigned long long)B_%s[i])%%%dULL); R_%s_%s[i]=ap_%s_%s(A_%s[i],s);}\n'%(N,t,lim+1,op,t,op,t,t)
            elif op=='addi':
                glob+='ap_word R_addi2_%s[%d];ap_word R_addi3_%s[%d];ap_word R_addi4_%s[%d];\n'%(t,N,t,N,t,N)
                body+=' for(int i=0;i<%d;i++){R_addi_%s[i]=ap_addi_%s(A_%s[i],1);R_addi2_%s[i]=ap_addi_%s(A_%s[i],-1);R_addi3_%s[i]=ap_addi_%s(A_%s[i],100);R_addi4_%s[i]=ap_addi_%s(A_%s[i],-77);}\n'%(N,t,t,t,t,t,t,t,t,t,t,t,t)
            else:
                body+=' for(int i=0;i<%d;i++){R_%s_%s[i]=ap_%s_%s(A_%s[i],B_%s[i]);}\n'%(N,op,t,op,t,t,t)
    open(fname,'w').write(src+glob+'int main(void){\n'+body+' return 0;}\n')
allops=['add','sub','mul','div','or','and','xor','nor','nand','xnor','shl','shr','addi']
if __name__=='__main__':
    T=['i4','i8','i16','i32','i64','u4','u8','u16','u32','u64']
    k=0
    for t in T:
        k+=1
        gen([t],k,'alu_%s.c'%t,allops)
