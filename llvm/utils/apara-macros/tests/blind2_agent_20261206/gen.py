import random, sys
INT=['i4','i8','i16','i32','i64','u4','u8','u16','u32','u64']
VT=['vi8','vi16','vi32','vu8','vu16','vu32']
RT=['vi4','vi8','vi16','vi32','vu4','vu8','vu16','vu32']
CT=['i4','i8','i16','i32','i64','u4','u8','u16','u32']
CM=['eq','gt','lt','ge','le','ne']
ALU=['add','sub','mul','and','or','xor','nor','nand','xnor']
MT=['i8','i16','i32','i64','u8','u16','u32','u64']
MW={'i8':1,'i16':2,'i32':4,'i64':8,'u8':1,'u16':2,'u32':4,'u64':8}
VCS=[('vi8','vu8'),('vu8','vi8'),('vi16','vu16'),('vu16','vi16'),('vi32','vu32'),('vu32','vi32')]
ALUMODE=False
def gen(seed, loopy=False):
    R=random.Random(seed); NV=R.choice([24,30,36] if ALUMODE else [6,10,16,24,30]); L=[]
    nh=R.randint(0,2)
    def v(): return 'v%d'%R.randrange(NV)
    def q(): return 'q%d'%R.randrange(4)
    def imm(): return R.choice([0,1,-1,5,100,-100,127,128,255,0x7fff,-32768,65535,0x12345678,-0x12345678])
    def stmt(d, helpers):
        k=R.random()
        if ALUMODE and R.random()<0.8: k=R.choice([R.uniform(0,0.36),R.uniform(0.56,0.62),R.uniform(0.38,0.5),R.uniform(0.74,0.77)])
        ind='  '*d
        if k<0.22:
            op=R.choice(ALU); t=R.choice(INT); return f'{ind}{v()} = ap_{op}_{t}({v()}, {v()});'
        if k<0.27:
            t=R.choice(INT); return f'{ind}{v()} = ap_addi_{t}({v()}, {imm()});'
        if k<0.31:
            t=R.choice(INT); return f'{ind}{v()} = ap_div_{t}({v()}, (({v()}) & 7) | 1);'
        if k<0.36:
            op=R.choice(['shl','shr']); t=R.choice(INT); return f'{ind}{v()} = ap_{op}_{t}({v()}, ({v()}) & 7);'
        if k<0.44:
            t=R.choice(VT); op=R.choice(['vadd','vsub','vmul','vadd_rep','vsub_rep','vmul_rep']); return f'{ind}{v()} = ap_{op}_{t}({v()}, {v()});'
        if k<0.50:
            t=R.choice(RT); op=R.choice(['vreduce_add','vreduce_max','vreduce_min','abs']); 
            if R.random()<0.15 and t in('vi32','vu32'): op='vreduce_mul'
            return f'{ind}{v()} = ap_{op}_{t}({v()});'
        if k<0.56:
            t=R.choice(RT); 
            if R.random()<0.5: return f'{ind}{v()} = ap_dot_{t}({v()}, {v()});'
            return f'{ind}{v()} = ap_dot_acc_{t}({v()}, {v()}, {v()});'
        if k<0.62:
            t=R.choice(CT); c=R.choice(CM); return f'{ind}{v()} = ap_cmov_{c}_{t}({v()}, {v()}, {v()});'
        if k<0.66:
            hi=R.randint(0,63); lo=R.randint(0,hi); return f'{ind}{v()} = ap_slice({v()}, {hi}, {lo});'
        if k<0.68: return f'{ind}{v()} = {v()} ^ ap_set({R.randint(0,7)}, {R.randint(0,65535)});'
        if k<0.70: return f'{ind}{v()} = ap_pack_64_32({v()}, {v()});'
        if k<0.74:
            a,b=R.choice(VCS); return f'{ind}{v()} = ap_vcast_{a}_from_{b}({v()});'
        if k<0.77:
            return f'{ind}{v()} = (ap_word)((unsigned long long)({v()}) * (unsigned long long)({v()}) + {abs(imm())}ULL);'
        if k<0.79:
            return f'{ind}if (({v()} & {R.choice([1,3,7,15])}) {R.choice(["==","!="])} {R.randint(0,1)}) {{ {v()} = ap_add_i64({v()}, {v()}); }} else {{ {v()} = ap_xor_i64({v()}, {v()}); }}'
        if k<0.85:
            t=R.choice(MT); w=MW[t]; sub=R.choice([0,1]) if w<8 else 0
            idx=f'(({v()} & {R.choice([3,7,15])}) * 8 + {R.randrange(0,8//w)*w if sub else 0})'
            return f'{ind}{v()} = ap_ld_{t}((char *)G + {idx});'
        if k<0.90:
            t=R.choice(MT); w=MW[t]; idx=f'(({v()} & {R.choice([3,7,15])}) * 8 + {R.randrange(0,8//w)*w})'
            return f'{ind}ap_st_{t}((char *)G + {idx}, {v()});'
        if k<0.92:
            return f'{ind}{v()} = ap_ld_be{R.choice([32,64])}((char *)G + ((({v()} & 7) * 8) + 0));'
        if k<0.94:
            return f'{ind}{q()} = ap_ld_u128((char *)G + ({v()} & 3) * 16);'
        if k<0.95:
            return f'{ind}ap_st_u128((char *)G + ({v()} & 3) * 16, {q()});'
        if k<0.965:
            return f'{ind}{q()}[{R.randint(0,1)}] = {v()}; {v()} = ap_xor_i64({q()}[{R.randint(0,1)}], {v()});'
        if k<0.975:
            return f'{ind}{{ ap_u256 w = ap_ld_u256((char *)G + ({v()} & 1) * 32); w[{R.randint(0,3)}] = {v()}; ap_st_u256((char *)G + ({v()} & 1) * 32, w); {v()} = ap_pack_64_16(w); }}'
        if k<0.985 and helpers:
            return f'{ind}{v()} = {R.choice(helpers)}({v()}, {v()});'
        if k<0.985:
            t=R.choice(['i8','i16','i32','u8','u16','u32']); st=R.choice([1,2,3,-1,-2,-3]); w=MW[t]
            base=(R.randint(0,7)*8) if st>0 else (R.randint(7,15)*8)
            return f'{ind}{{ long long ix = {base}; {v()} = ap_xor_i64({v()}, ap_ldpi_{t}((char *)G, &ix, {st})); {v()} = ap_add_i64({v()}, ix); }}'
        c=R.randrange(7)
        if c==0:
            t=R.choice(['u8','i8','u16','u32']); return f'{ind}{{ int c = 0; while (c < 6 && ap_and_{t}({v()}, {v()}) != 0) {{ {v()} = ap_shr_{t}({v()}, 1); {v()} = ap_add_i64({v()}, c); c++; }} }}'
        if c==1:
            return f'{ind}H[({v()} & 31)] = (unsigned char)({v()});'
        if c==2:
            return f'{ind}{v()} = ap_xor_i64({v()}, H[({v()} & 31)]);'
        if c==3:
            t=R.choice(['u8','u16','u32']); w=MW[t]
            return f'{ind}ap_st_{t}(H + (({v()} & 7) * 4 / {w}) * {w}, {v()});'
        if c==4:
            t=R.choice(['i8','u8','i16','u16','i32','u32']); w=MW[t]
            return f'{ind}{v()} = ap_ld_{t}(H + (({v()} & 7) * 4 / {w}) * {w});'
        if c==5:
            return f'{ind}{v()} = ap_ld_be32(H + (({v()} & 7) * 4));'
        return f'{ind}{v()} = ap_nor_i64({v()}, {v()});'
    helpers=[]
    out=['#include <apara_c.h>','long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[%d]; int nloop = %d, nlim = %d;'%(NV+4,(R.randint(9,40) if loopy else R.randint(1,5)),R.randint(0,40 if loopy else 4))]
    out.append('static const long long INIT[%d] = {%s};'%(NV+16, ','.join(str(R.choice([R.randint(-2**63,2**63-1),R.randint(-1000,1000),R.randint(0,255),0x80,-1,0x7f7f7f7f7f7f7f7f])) +'LL' if False else '(long long)%sULL'%hex(R.getrandbits(64)) if R.random()<0.6 else str(R.randint(-300,300)) for _ in range(NV+16))))
    for i in range(nh):
        name=f'h{i}'; helpers.append(name)
        body=[]
        out.append(f'__attribute__((noinline)) ap_word {name}(ap_word v0, ap_word v1) {{ ap_word v2=v0, v3=v1;')
        for _ in range(R.randint(2,5)):
            op=R.choice(ALU); t=R.choice(INT); a,b,c=[f'v{R.randrange(4)}' for _ in range(3)]
            out.append(f'  v{R.randrange(4)} = ap_{op}_{t}({a}, {b});')
        out.append('  return ap_add_i64(v2, v3); }')
    out.append('int main(void) {')
    out.append('  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));')
    out.append('  ap_word '+', '.join(f'v{i} = INIT[{i%(NV+16)+ (16 if False else 0)}]' for i in range(NV))+';')
    out.append('  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);')
    ns=R.randint(25,70)
    d=1
    i=0
    while i<ns:
        k=R.random()
        if k<(0.3 if loopy else 0.08):
            if loopy and R.random()<0.35:
                t=R.choice(["i8","i16","i32","u8","u16","u32","i64"]); w=MW[t]; st=R.choice([1,2,3]); T=min(R.randint(3,30),120//(w*st)); neg=R.random()<0.4
                out.append(f"  {{ long long ix = {128-w if neg else 0}; for (int j = 0; j < {T}; j++) {{ v{R.randrange(NV)} = ap_{R.choice(['add','xor','sub','mul'])}_i64(v{R.randrange(NV)}, ap_ldpi_{t}((char *)G, &ix, {-st if neg else st})); v{R.randrange(NV)} = {R.choice(['ap_add_i32','ap_xor_i64'])}(v{R.randrange(NV)}, j); }} }}"); i+=1; continue
            out.append(f'  for (int i{i} = 0; i{i} < {R.choice(["nloop","nlim",R.choice([8,12,16,33])]) if loopy else R.choice(["nloop","nlim",R.randint(1,6)])}; i{i}++) {{')
            for _ in range(R.randint(4,10) if loopy else R.randint(2,6)): out.append(stmt(2,helpers)); i+=1
            if R.random()<0.5: out.append(f'    v{R.randrange(NV)} = ap_add_i64(v{R.randrange(NV)}, i{i-0});'.replace('i%d;'%i, 'i%d;'%(i)) if False else f'    v{R.randrange(NV)} = ap_add_i64(v{R.randrange(NV)}, (ap_word)i{i-0 if False else ""});' if False else '    ;')
            out.append('  }')
        elif k<0.12:
            out.append(f'  if (v{R.randrange(NV)} {R.choice([">","<","==","!="])} {R.randint(-5,5)}) {{')
            for _ in range(R.randint(1,3)): out.append(stmt(2,helpers)); i+=1
            out.append('  } else {')
            for _ in range(R.randint(1,3)): out.append(stmt(2,helpers)); i+=1
            out.append('  }')
        else:
            out.append(stmt(1,helpers)); i+=1
    out.append('  '+' '.join(f'OUT[{i}] = v{i};' for i in range(NV)))
    out.append('  OUT[%d] = q0[0] ^ q1[1]; OUT[%d] = q2[0] ^ (q3[1] >> 3); return 0; }'%(NV,NV+1))
    return '\n'.join(out)+'\n'
if __name__=='__main__':
    if len(sys.argv)>3: ALUMODE=True
    for s in range(int(sys.argv[1]),int(sys.argv[2])):
        open(f'progs/g{s:03d}.c','w').write(gen(s, s%2==1 or s>=100))
