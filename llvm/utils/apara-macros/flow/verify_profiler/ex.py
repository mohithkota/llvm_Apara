import sys,collections
from vp import *
p=sys.argv[1]
r=BASE+'/'+p+'/c1_inl/run/'
runs=block_runs(parse_mcode(r+'m.aligned.mcode'),trace_counts(r+'m.log.gz'))
lm=parse_lines(r+'lines.txt')
d=collections.defaultdict(list)
for lab,(fn,locs) in lm.items():
    if lab not in runs: continue
    for L in locs:
        (ifn,off,base,dup),chain=parse_loc(L)
        if len(chain)==0: d[(ifn,off,base)].append((lab,round(runs[lab][1]),dup,runs[lab][2]))
for k,v in sorted(d.items()):
    if len(set(x[1]*x[2] for x in v))>1: print(k,v)
