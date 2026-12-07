import random,sys
IT=['i4','i8','i16','i32','i64','u4','u8','u16','u32','u64']
VT=['vi8','vi16','vi32','vu8','vu16','vu32']
def gen(seed,fname,nops=70):
    r=random.Random(seed)
    N=12
    W=[r.choice([0,1,0xffffffffffffffff,0x8000000000000000,0x7fffffffffffffff,0x8000000000000081,0x80,0x8000,0x80000000,0xff,0xffff])|0 if r.random()<.4 else r.getrandbits(64) for _ in range(N)]
    s='#include <apara_c.h>\nstatic const unsigned long long cI[%d]={%s};\nap_word I[%d];\nap_word O[%d];\n'%(N,','.join('0x%xULL'%w for w in W),N,nops)
    body=' for(int i=0;i<%d;i++)I[i]=(ap_word)cI[i];\n'%N
    vars=['I[%d]'%i for i in range(N)]
    lines=[]
    for k in range(nops):
        a=r.choice(vars[-14:] if r.random()<.7 else vars); b=r.choice(vars[-14:] if r.random()<.7 else vars); c=r.choice(vars)
        kind=r.random(); v='v%d'%k
        if kind<.35:
            t=r.choice(IT); op=r.choice(['add','sub','mul','or','and','xor','nor','nand','xnor','addi'])
            if op=='addi': e='ap_addi_%s(%s,%d)'%(t,a,r.choice([1,-1,5,-6,7,-8,0]))
            else: e='ap_%s_%s(%s,%s)'%(op,t,a,b)
        elif kind<.42:
            t=r.choice(IT); op=r.choice(['shl','shr']); e='ap_%s_%s(%s,ap_and_u64(%s,7))'%(op,t,a,b)
        elif kind<.47:
            t=r.choice([x for x in IT if x[0]=='u']); e='ap_div_%s(%s,ap_or_u64(%s,1))'%(t,a,b)
            if t=='u4' or t=='u8' or t=='u16' or t=='u32' or True: pass
        elif kind<.60:
            t=r.choice(IT[:5]+IT[6:9]); e='ap_cmov_%s_%s(%s,%s,%s)'%(r.choice(['eq','gt','lt','ge','le','ne']),t,a,b,c)
        elif kind<.72:
            d=r.choice(['i8','i16','i32','i64','u8','u16','u32','u64']); s_=r.choice(IT); e='ap_cast_%s_from_%s(%s)'%(d,s_,a)
        elif kind<.88:
            t=r.choice(VT); op=r.choice(['vadd','vsub','vmul','vadd_rep','vmul_rep','vsub_rep']); e='ap_%s_%s(%s,%s)'%(op,t,a,b)
        elif kind<.95:
            t=r.choice(['vi4','vi8','vi16','vi32','vu4','vu8','vu16','vu32']); op=r.choice(['vreduce_add','vreduce_max','vreduce_min','abs','dot']); 
            e='ap_%s_%s(%s)'%(op,t,a) if op!='dot' else 'ap_dot_acc_%s(%s,%s,%s)'%(t,c,a,b)
        else:
            d,sx=r.choice([('vi16','vi8'),('vu16','vi8'),('vi32','vu16'),('vu8','vu4')]); e='(ap_vcast_%s_from_%s(%s))[%d]'%(d,sx,a,r.randrange(2))
        lines.append(' ap_word %s=%s;\n'%(v,e)); vars.append(v)
        lines.append(' O[%d]=%s;\n'%(k,v))
    open(fname,'w').write(s+'int main(void){\n'+body+''.join(lines)+' return 0;}\n')
for k in range(12): gen(500+k,"fz_%02d.c"%k)
