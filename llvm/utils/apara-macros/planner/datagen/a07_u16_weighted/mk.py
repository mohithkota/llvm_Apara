base=open('a07_u16_weighted.c').read()
ia=base.index('    int bad = 0;'); ib=base.index('    g_checksum')
head=base[:ia]; tail=base[ib:]
UF='_Pragma("clang loop unroll(full)")'
head_u=head.replace('#pragma clang loop unroll_count(4)\n',UF+'\n')
assert head_u!=head
cs_part_orig=base[ia:ib]
REF1='''    int bad = 0;
    uint32_t cs = 0;
    for (int r = 0; r < NR; r++) {
        uint64_t d0 = g_D[r * K], d1 = g_D[r * K + 1], d2 = g_D[r * K + 2], d3 = g_D[r * K + 3], d4 = g_D[r * K + 4], d5 = g_D[r * K + 5];
        for (int w = 0; w < NW; w++) {
            int idx = r * NW + w;
            const uint16_t *wt = &g_Wt[w * K];
            uint64_t s = d5 * wt[5] + d4 * wt[4] + d3 * wt[3] + d2 * wt[2] + d1 * wt[1] + d0 * wt[0];
            g_ref[idx] = s;
            bad += (s != g_ws[idx]);
            cs = cs * 13u + (uint32_t)(g_ws[idx] ^ (g_ws[idx] >> 32));
        }
    }
'''
REF1u=REF1.replace('        for (int w = 0; w < NW; w++) {',' '*8+UF+'\n        for (int w = 0; w < NW; w++) {')
REF2='''    int bad = 0;
    uint32_t cs = 0;
    for (int r = 0; r < NR; r++) {
        long long q0 = __apx1_0[r][0], q1 = __apx1_0[r][1];
        for (int w = 0; w < NW; w++) {
            int idx = r * NW + w;
            uint64_t s = (unsigned long long)__dot_acc_vu16(__dot_acc_vu16(0, q0, __apx1_1[w][0]), q1, __apx1_1[w][1]);
            g_ref[idx] = s;
            bad += (s != g_ws[idx]);
            cs = cs * 13u + (uint32_t)(g_ws[idx] ^ (g_ws[idx] >> 32));
        }
    }
'''
REF2u=REF2.replace('        for (int w = 0; w < NW; w++) {',' '*8+UF+'\n        for (int w = 0; w < NW; w++) {')
# A6: only the checksum chain split in 2 (independent copies) with orig ref
REF3=cs_part_orig
c={'A1':(head,REF1),'A2':(head,REF2),'A3':(head_u,cs_part_orig),'A4':(head_u,REF1u),'A5':(head_u,REF2u)}
for k,(h,m) in c.items(): open(k+'.c','w').write(h+m+tail)
REF6='''    int bad = 0;
    uint32_t cs = 0;
    for (int r = 0; r < NR; r++) {
        long long q0 = __apx1_0[r][0], q1 = __apx1_0[r][1];
        uint32_t rc = 0; int nb = 0;
        _Pragma("clang loop unroll(full)")
        for (int w = 0; w < NW; w++) {
            int idx = r * NW + w;
            uint64_t s = (unsigned long long)__dot_acc_vu16(__dot_acc_vu16(0, q0, __apx1_1[w][0]), q1, __apx1_1[w][1]);
            g_ref[idx] = s;
            bad += (s != g_ws[idx]);
            uint32_t x = (uint32_t)(g_ws[idx] ^ (g_ws[idx] >> 32));
            rc += x * (w == 0 ? 28561u : w == 1 ? 2197u : w == 2 ? 169u : w == 3 ? 13u : 1u);
        }
        cs = cs * 371293u + rc;
    }
'''
open('A6.c','w').write(head_u+REF6+tail)
