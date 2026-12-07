import sys,collections,re
f=sys.argv[1]; a=int(sys.argv[2]); b=int(sys.argv[3]); c=collections.Counter(); nb=0
for l in open(f).read().split('\n')[a-1:b]:
    l=l.strip()
    if l=='||': nb+=1; continue
    if not l or l==';' or l.startswith('//') or l.endswith(':'): continue
    t=l.split()
    k=t[0]
    if k in('$ld','$st','$dot','$cast','$cmov','$v'): k+=' '+t[1]
    c[k]+=1
print('bundles',nb,'instr',sum(v for k,v in c.items() if k!='$null'));print(sorted(c.items(),key=lambda x:-x[1]))
