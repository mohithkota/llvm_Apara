import random
M=(1<<64)-1
def words(rnd,N=40):
    w=[0,M,0x8000000000000000,0x7fffffffffffffff,0x0102030405060708,0x8080808080808080,0x7f7f7f7f7f7f7f7f,0x00ff00ff00ff00ff,0xf0f0f0f0f0f0f0f0,0x8000800080008000,0x7fff7fff7fff7fff,0x8000000080000000,0x7fffffff7fffffff,0xffffffff00000001,0x8888888888888888,0x7777777777777777,0x1]
    while len(w)<N: w.append(rnd.getrandbits(64))
    return w
def tab(name,vs): return 'static const unsigned long long %s[%d]={%s};\n'%(name,len(vs),', '.join('0x%xULL'%v for v in vs))
def prog(fname,seed,builder):
    rnd=random.Random(seed); g='';b='';
    W=words(rnd); V=[rnd.getrandbits(64) for _ in W]; N=len(W)
    g+=tab('cA',W)+tab('cB',V)+'ap_word A[%d],B[%d];\n'%(N,N)
    b+=' for(int i=0;i<%d;i++){A[i]=(ap_word)cA[i];B[i]=(ap_word)cB[i];}\n'%N
    g2,b2=builder(N)
    open(fname,'w').write('#include <apara_c.h>\n'+g+g2+'int main(void){\n'+b+b2+' return 0;}\n')
def loop(N,body): return ' for(int i=0;i<%d;i++){%s}\n'%(N,body)
LT=['vi8','vi16','vi32','vu8','vu16','vu32']
def b_arith(types):
    def f(N):
        g='';b=''
        for t in types:
            for op in ['vadd','vsub','vmul','vadd_rep','vsub_rep','vmul_rep']:
                g+='ap_word R_%s_%s[%d];\n'%(op,t,N)
                b+=loop(N,'R_%s_%s[i]=ap_%s_%s(A[i],B[i]);'%(op,t,op,t))
        return g,b
    return f
def b_red(types):
    def f(N):
        g='';b=''
        for t in types:
            ops=['vreduce_add','vreduce_max','vreduce_min']+(['vreduce_mul'] if t.endswith('32') else [])
            for op in ops:
                g+='ap_word R_%s_%s[%d];\n'%(op,t,N)
                b+=loop(N,'R_%s_%s[i]=ap_%s_%s(A[i]);'%(op,t,op,t))
            for op in ['dot']:
                g+='ap_word R_dot_%s[%d],R_dota_%s[%d];\n'%(t,N,t,N)
                b+=loop(N,'R_dot_%s[i]=ap_dot_%s(A[i],B[i]);R_dota_%s[i]=ap_dot_acc_%s(B[(i+3)%%%d],A[i],B[i]);'%(t,t,t,t,N))
            g+='ap_word R_abs_%s[%d];\n'%(t,N)
            b+=loop(N,'R_abs_%s[i]=ap_abs_%s(A[i]);'%(t,t))
        return g,b
    return f
def b_vcast(pairs):
    def f(N):
        g='';b=''
        for d,s,kind in pairs:
            nm='%s_%s'%(d,s)
            if kind=='S':
                g+='ap_word R_%s[%d];\n'%(nm,N); b+=loop(N,'R_%s[i]=ap_vcast_%s_from_%s(A[i]);'%(nm,d,s))
            elif kind=='W':
                g+='ap_word R_%s[%d];\n'%(nm,2*N); b+=loop(N,'ap_u128 v=ap_vcast_%s_from_%s(A[i]);R_%s[2*i]=v[0];R_%s[2*i+1]=v[1];'%(d,s,nm,nm))
            else:
                g+='ap_word R_%s[%d];\n'%(nm,N); b+=loop(N,'R_%s[i]=ap_vcast_%s_from_%s(A[i],B[i]);'%(nm,d,s))
        return g,b
    return f
def vcast_pairs():
    P=[]
    for dk in ['vi','vu']:
        for sk in ['vi','vu']:
            for w in [4,8,16,32]: P.append((dk+str(w),sk+str(w),'S'))
            for ds,ss in [(8,4),(16,8),(32,16)]: P.append((dk+str(ds),sk+str(ss),'W'))
            for ds,ss in [(4,8),(8,16),(16,32)]: P.append((dk+str(ds),sk+str(ss),'N'))
    return P
def b_scast(srcs):
    def f(N):
        g='';b=''
        for s in srcs:
            for d in ['i8','i16','i32','i64','u8','u16','u32','u64']:
                g+='ap_word R_%s_%s[%d];\n'%(d,s,N); b+=loop(N,'R_%s_%s[i]=ap_cast_%s_from_%s(A[i]);'%(d,s,d,s))
        return g,b
    return f
if __name__=='__main__':
    prog('vec_arith_s.c',201,b_arith(['vi8','vi16','vi32']))
    prog('vec_arith_u.c',202,b_arith(['vu8','vu16','vu32']))
    prog('vec_red_s.c',203,b_red(['vi4','vi8','vi16','vi32']))
    prog('vec_red_u.c',204,b_red(['vu4','vu8','vu16','vu32']))
    P=vcast_pairs()
    prog('vcast_a.c',205,b_vcast([p for p in P if p[0][1]=='i' and p[1][1]=='i']))
    prog('vcast_b.c',206,b_vcast([p for p in P if p[0][1]=='i' and p[1][1]=='u']))
    prog('vcast_c.c',207,b_vcast([p for p in P if p[0][1]=='u' and p[1][1]=='i']))
    prog('vcast_d.c',208,b_vcast([p for p in P if p[0][1]=='u' and p[1][1]=='u']))
    S=['i4','i8','i16','i32','i64','u4','u8','u16','u32','u64']
    for k in range(5): prog('scast_%d.c'%k,210+k,b_scast(S[2*k:2*k+2]))
