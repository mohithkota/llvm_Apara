import sys
P=int(sys.argv[2]); out=sys.argv[1]; order=sys.argv[3] if len(sys.argv)>3 else '01234'; tg=int(sys.argv[4]) if len(sys.argv)>4 else 0; X4=0; VM=sys.argv[5] if len(sys.argv)>5 else '4,8,16'
orig=open('/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow/dg009_bit_ops/dg009_bit_ops.c').read()
a=orig.index('/* KERNEL BEGIN */')+len('/* KERNEL BEGIN */'); b=orig.index('/* KERNEL END */')
L=[]
def each(fmt):  # emit fmt for each pair j
    for j in range(P): L.append('        '+fmt.replace('@',str(j)))
L.append('    uint64_t tot = 0;')
L.append('    for (int32_t k = 0; k < N / 2; k += %d) {'%P)
each('uint32_t a@ = g_w[2 * k + 2*@], b@ = g_w[2 * k + 2*@ + 1];')
each('uint64_t X@ = (uint64_t)ap_pack_64_32((ap_word)a@, (ap_word)b@);')

def G1():
    each('uint64_t t1_@ = (X@ >> 1) & 0x5555555555555555ull;')
    each('uint64_t p@ = X@ - t1_@;')
    each('uint64_t v@ = (p@ << 1) - t1_@;')
def G2():
    each('p@ = (p@ & 0x3333333333333333ull) + ((p@ >> 2) & 0x3333333333333333ull);')
    each('uint32_t ph@ = (uint32_t)ap_dot_vu4(p@, 0x1111111100000000ull);')
    each('uint32_t pl@ = (uint32_t)ap_dot_vu4(p@, 0x0000000011111111ull);')
    if tg==2:
        pass
    elif tg==0:
        each('tot = (uint64_t)ap_dot_acc_vu4((ap_word)tot, (ap_word)p@, 0x1111111111111111ull);')
    else:
        gs=[list(range(i,min(i+3,P))) for i in range(0,P,3)]
        for n,g in enumerate(gs): L.append('        uint64_t g%d = '%n+' + '.join('p%d'%j for j in g)+';')
        for n,g in enumerate(gs): L.append('        tot = (uint64_t)ap_dot_acc_vu4((ap_word)tot, (ap_word)g%d, 0x1111111111111111ull);'%n)
    each('g_pop[2 * k + 2*@] = (uint8_t)ph@; g_pop[2 * k + 2*@ + 1] = (uint8_t)pl@;')
    each('g_par[2 * k + 2*@] = (uint8_t)(ph@ & 1u); g_par[2 * k + 2*@ + 1] = (uint8_t)(pl@ & 1u);')
def G3():
    if X4:
        each('v@ = ((v@ >> 2) & 0x3333333333333333ull) | (uint64_t)ap_vmul_rep_vu4((ap_word)v@, 4);')
    else:
        each('v@ = ((v@ >> 2) & 0x3333333333333333ull) | ((v@ & 0x3333333333333333ull) << 2);')
    for s_,m,t in ((4,'0x0F0F0F0F0F0F0F0Full','vu8'),(8,'0x00FF00FF00FF00FFull','vu16'),(16,'0x0000FFFF0000FFFFull','vu32')):
        if str(s_) in VM:
            each('v@ = ((v@ >> %d) & %s) | (uint64_t)ap_vmul_rep_%s((ap_word)v@, %d);'%(s_,m,t,1<<s_))
        else:
            each('v@ = ((v@ >> %d) & %s) | ((v@ & %s) << %d);'%(s_,m,m,s_))
    each('g_rev[2 * k + 2*@] = (uint32_t)(v@ >> 32); g_rev[2 * k + 2*@ + 1] = (uint32_t)v@;')
def G4():
    each('uint64_t l@ = (uint64_t)v@ & (uint64_t)ap_vsub_vu32(0, (ap_word)v@);')
    each('uint64_t e@ = (uint64_t)ap_vsub_rep_vu32(ap_vcast_vf32_from_vu32((ap_word)l@) >> 23, 127);')
    each('g_clz[2 * k + 2*@] = (uint8_t)ap_cmov_eq_u32((ap_word)(v@ >> 32), 32, (ap_word)(e@ >> 32)); g_clz[2 * k + 2*@ + 1] = (uint8_t)ap_cmov_eq_u32((ap_word)(uint32_t)v@, 32, (ap_word)e@);')
G={'1':G1,'2':G2,'3':G3,'4':G4}
for c in order:
    if c!='0': G[c]()
L.append('    }')
if tg==2:
    L.append('    uint64_t ta[8] = {0,0,0,0,0,0,0,0};')
    L.append('    _Pragma("clang loop unroll(full)")')
    L.append('    for (int32_t m = 0; m < N / 8; m += 8) {')
    for q in range(8):
        L.append('        ta[%d] = (uint64_t)ap_dot_acc_vu8((ap_word)ta[%d], ap_ld_be64(&g_pop[8 * (m + %d)]), 0x0101010101010101ull);'%(q,q,q))
    L.append('    }')
    L.append('    tot = ta[0]+ta[1]+ta[2]+ta[3]+ta[4]+ta[5]+ta[6]+ta[7];')
L.append('    g_totalpop = (uint32_t)tot;\n')
open(out,'w').write('#include <apara_c.h>\n'+orig[:a]+'\n'+'\n'.join(L)+'\n'+orig[b:])
