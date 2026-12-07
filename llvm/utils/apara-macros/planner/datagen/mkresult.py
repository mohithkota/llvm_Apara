import sys,re,os,json
P=sys.argv[1]; names=[]
meta={}
for l in open(f'{P}/meta.txt'):
    if l.strip() and not l.startswith('#'):
        n,b,t=[x.strip() for x in l.split('|')]; meta[n]=(b,t); names.append(n)
def fam(w):
    f=[]
    for k,pat in [('$dot','dot \('),('$vreduce','vreduce'),('$pack','\\$pack|pack'),('$slice','slice'),('$cmov','select \(cmov'),('lane $v','vector arith'),('$abs lanes','\\$abs'),('vector $cast','vector cast|vcast')]:
        if re.search(pat,w): f.append(k)
    return f
rows=[];best=None
for n in ['c1']+names:
    if n=='c1':
        w=open(f'{P}/watch_c1.txt').read(); ok='CORRECT (baseline)'
        b,t='compile 1 (inlined original)','as source'
    else:
        w=open(f'{P}/watch_{n}.txt').read(); c=open(f'{P}/check_{n}.txt').read()
        ok='yes' if 'VERDICT: CORRECT' in c else 'NO'
        b,t=meta[n]
    m=re.search(r'kernel ticks\s+([\d,]+)\s+instructions\s+([\d,]+)\s+IPB\s+([\d.]+)',w)
    kt=int(m.group(1).replace(',','')); ipb=m.group(3)
    fs=fam(w)
    if n=='c1': c1=kt;c1f=set(fs)
    rows.append((n,b,fs,t,ok,kt,ipb))
    if n!='c1' and ok=='yes' and (best is None or kt<best[5]): best=rows[-1]
out=[f'# RESULT {P}\n','| candidate | blocks | families in machine code | types | correct | kernel ticks | IPB |','|---|---|---|---|---|---|---|']
for r in rows:
    mark=' **BEST**' if best and r[0]==best[0] else ''
    out.append(f'| {r[0]}{mark} | {r[1]} | {", ".join(r[2])} | {r[3]} | {r[4]} | {r[5]:,} | {r[6]} |')
out.append(f'\nc1 kernel ticks {c1:,}; best {best[0]} {best[5]:,} (x{c1/best[5]:.2f}); families added over c1: {sorted(set(best[2])-c1f)}')
open(f'{P}/RESULT.md','w').write('\n'.join(out)+'\n')
print('\n'.join(out)); json.dump({'c1':c1,'best':best[0],'bt':best[5],'added':sorted(set(best[2])-c1f)},open(f'{P}/best.json','w'))
