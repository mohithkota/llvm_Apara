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
each('uint64_t t1_@ = (X@ >> 1) & 0x5555555555555555ull;')
each('uint64_t p@ = X@ - t1_@;')
each('uint64_t v@ = (p@ << 1) - t1_@;')
each('p@ = (p@ & 0x3333333333333333ull) + ((p@ >> 2) & 0x3333333333333333ull);')
each('uint32_t ph@ = (uint32_t)ap_dot_vu4(p@, 0x1111111100000000ull);')
each('uint32_t pl@ = (uint32_t)ap_dot_vu4(p@, 0x0000000011111111ull);')
each('tot = (uint64_t)ap_dot_acc_vu4((ap_word)tot, (ap_word)p@, 0x1111111111111111ull);')
each('g_pop[2 * k + 2*@] = (uint8_t)ph@; g_pop[2 * k + 2*@ + 1] = (uint8_t)pl@;')
each('g_par[2 * k + 2*@] = (uint8_t)(ph@ & 1u); g_par[2 * k + 2*@ + 1] = (uint8_t)(pl@ & 1u);')
# rev
for s,m in ((2,'0x3333333333333333ull'),):
    each('v@ = ((v@ >> %d) & %s) | ((v@ & %s) << %d);'%(s,m,m,s))
for s,m,t in ((4,'0x0F0F0F0F0F0F0F0Full','vu8'),(8,'0x00FF00FF00FF00FFull','vu16'),(16,'0x0000FFFF0000FFFFull','vu32')):
    each('v@ = ((v@ >> %d) & %s) | (uint64_t)ap_vmul_rep_%s((ap_word)v@, %d);'%(s,m,t,1<<s))
each('g_rev[2 * k + 2*@] = (uint32_t)(v@ >> 32); g_rev[2 * k + 2*@ + 1] = (uint32_t)v@;')
# clz via rev: l = v & -v (lowest set bit of rev), float exponent of l = ctz(rev) = clz(x)
each('uint64_t l@ = (uint64_t)v@ & (uint64_t)ap_vsub_vu32(0, (ap_word)v@);')
each('uint64_t e@ = (uint64_t)ap_vsub_rep_vu32(ap_vcast_vf32_from_vu32((ap_word)l@) >> 23, 127);')
each('uint32_t ch@ = (uint32_t)(e@ >> 32), cl@ = (uint32_t)e@;')
each('g_clz[2 * k + 2*@] = (uint8_t)ap_cmov_eq_u32((ap_word)(v@ >> 32), 32, (ap_word)ch@); g_clz[2 * k + 2*@ + 1] = (uint8_t)ap_cmov_eq_u32((ap_word)(uint32_t)v@, 32, (ap_word)cl@);')
L.append('    }')
L.append('    g_totalpop = (uint32_t)tot;\n')
open(out,'w').write('#include <apara_c.h>\n'+orig[:a]+'\n'+'\n'.join(L)+'\n'+orig[b:])
