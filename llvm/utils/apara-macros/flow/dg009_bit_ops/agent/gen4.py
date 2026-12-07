import sys
P=int(sys.argv[2]); out=sys.argv[1]
orig=open('/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow/dg009_bit_ops/dg009_bit_ops.c').read()
a=orig.index('/* KERNEL BEGIN */')+len('/* KERNEL BEGIN */'); b=orig.index('/* KERNEL END */')
L=[]
def each(fmt):  # emit fmt for each pair j
    for j in range(P): L.append('        '+fmt.replace('@',str(j)))
L.append('    uint64_t tot = 0;')
L.append('    for (int32_t k = 0; k < N / 2; k += %d) {'%P)
each('uint32_t a@ = g_w[2 * k + 2*@], b@ = g_w[2 * k + 2*@ + 1];')
each('uint64_t X@ = (uint64_t)ap_pack_64_32((ap_word)a@, (ap_word)b@);')
# popcount
each('uint64_t p@ = X@ - ((X@ >> 1) & 0x5555555555555555ull);')
each('p@ = (p@ & 0x3333333333333333ull) + ((p@ >> 2) & 0x3333333333333333ull);')
each('p@ = (p@ + (p@ >> 4)) & 0x0F0F0F0F0F0F0F0Full;')
each('uint32_t ph@ = (uint32_t)ap_dot_vu8(p@, 0x0101010100000000ull);')
each('uint32_t pl@ = (uint32_t)ap_dot_vu8(p@, 0x0000000001010101ull);')
L.append('        uint64_t ps = '+' + '.join('p%d'%j for j in range(P))+';')
L.append('        tot = (uint64_t)ap_dot_acc_vu8((ap_word)tot, (ap_word)ps, 0x0101010101010101ull);')
each('g_pop[2 * k + 2*@] = (uint8_t)ph@; g_pop[2 * k + 2*@ + 1] = (uint8_t)pl@;')
each('g_par[2 * k + 2*@] = (uint8_t)(ph@ & 1u); g_par[2 * k + 2*@ + 1] = (uint8_t)(pl@ & 1u);')
# rev
each('uint64_t v@ = X@;')
for s,m in ((1,'0x5555555555555555ull'),(2,'0x3333333333333333ull')):
    each('v@ = ((v@ >> %d) & %s) | ((v@ & %s) << %d);'%(s,m,m,s))
for s,m,t in ((4,'0x0F0F0F0F0F0F0F0Full','vu8'),(8,'0x00FF00FF00FF00FFull','vu16'),(16,'0x0000FFFF0000FFFFull','vu32')):
    each('v@ = ((v@ >> %d) & %s) | (uint64_t)ap_vmul_rep_%s((ap_word)v@, %d);'%(s,m,t,1<<s))
each('g_rev[2 * k + 2*@] = (uint32_t)(v@ >> 32); g_rev[2 * k + 2*@ + 1] = (uint32_t)v@;')
# clz via rev: t = ~(v | -v) (lane-wise 32-bit negate), clz = popcount(t)
each('uint64_t t@ = ~((uint64_t)v@ | (uint64_t)ap_vsub_vu32(0, (ap_word)v@));')
each('uint64_t q@ = t@ - ((t@ >> 1) & 0x5555555555555555ull);')
each('q@ = (q@ & 0x3333333333333333ull) + ((q@ >> 2) & 0x3333333333333333ull);')
each('q@ = (q@ + (q@ >> 4)) & 0x0F0F0F0F0F0F0F0Full;')
each('g_clz[2 * k + 2*@] = (uint8_t)ap_dot_vu8(q@, 0x0101010100000000ull); g_clz[2 * k + 2*@ + 1] = (uint8_t)ap_dot_vu8(q@, 0x0000000001010101ull);')
L.append('    }')
L.append('    g_totalpop = (uint32_t)tot;\n')
open(out,'w').write('#include <apara_c.h>\n'+orig[:a]+'\n'+'\n'.join(L)+'\n'+orig[b:])
