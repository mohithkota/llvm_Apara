import sys,re,collections
from vp import *
def last_bfi(path):
    funcs={};cur=None;blocks=None
    for ln in open(path):
        m=re.match(r'block-frequency-info: (\S+)',ln)
        if m: cur=m.group(1);funcs[cur]={};continue
        m=re.match(r' - BB(\d+)\[(.*?)\]: float = ([\d.eE+-]+), int = (\d+)(?:, count = (\d+))?',ln)
        if m and cur: funcs[cur][int(m.group(1))]=(m.group(2),float(m.group(3)),int(m.group(5)) if m.group(5) else None)
    return funcs
def run(prog,out,dirname='bfi_inl_real'):
    r=BASE+'/'+prog+'/'+dirname+'/run/'
    blocks=parse_mcode(r+'m.aligned.mcode'); cnt=trace_counts(r+'m.log.gz'); runs=block_runs(blocks,cnt)
    funcs=last_bfi(r+'llc.err')
    total_real=sum(cnt.values()); pred=0;pred_cnt=0;rows=[];missing=[];covered=set()
    for F,bl in funcs.items():
        if F not in runs: out.append(f'  func {F} not in image');continue
        entry=runs[F][0]
        for n,(irn,fl,c) in bl.items():
            lab=F if n==0 else f'{F}_bb{n}'
            if lab not in runs: missing.append((lab,irn));continue
            covered.add(lab)
            real=runs[lab][0]; nb=runs[lab][2]
            p=fl*entry
            pred+=p*nb; pred_cnt+=(c or 0)*nb
            rows.append((lab,irn,nb,real,p,c))
    # blocks in image not printed
    unprinted=[(l,runs[l][0],runs[l][2]) for l in runs if l not in covered and runs[l][2]>0 and not l.startswith('apara')]
    tick_unp=sum(a*b for _,a,b in unprinted)
    qs=open(r+'m.qlog').read(); m=re.search(r'Stopped after (\d+) ticks',qs)
    out.append(f'## C2 {prog}: real ticks(trace)={total_real} qlog={m.group(1) if m else None}; sum(bundles*float*entry)={pred:.0f} err={100*(pred-total_real)/total_real:+.1f}%; using LLVM count={pred_cnt:.0f}; labels printed but absent from image={len(missing)}; image blocks not printed={len(unprinted)} (real ticks in them {tick_unp})')
    # ticks real by printed blocks
    real_in=sum(x[3]*x[2] for x in rows)
    out.append(f'  real ticks in matched blocks={real_in}; blocks matched={len(rows)}; exact (|rel|<1%)={sum(1 for x in rows if abs(x[4]-x[3])<=0.01*max(1,x[3]))}')
    rows.sort(key=lambda x:-abs(x[4]-x[3])*x[2])
    for lab,irn,nb,real,p,c in rows[:5]:
        out.append(f'  WORST {lab}[{irn}] bundles={nb} real_runs={real} llvm={p:.1f} (count={c}) tick_err={(p-real)*nb:+.0f}')
    for u in sorted(unprinted,key=lambda x:-x[1]*x[2])[:3]: out.append(f'  UNPRINTED {u}')
    return total_real
if __name__=='__main__':
    out=[]
    for p in sys.argv[1:]: run(p,out)
    print('\n'.join(out))
