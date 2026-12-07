import sys,re,gzip,collections,os
BASE=os.environ.get('VBASE','/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow/est10')
def parse_mcode(path):
    """returns list of blocks: (label, pc, nbundles) ; bundles start at '||' lines"""
    blocks=[];cur=None
    for ln in open(path):
        s=ln.strip()
        m=re.match(r'^([A-Za-z_][\w.$]*):\s*(//\s*pc=0x([0-9a-fA-F]+))?',ln)
        if m and not ln.startswith(' '):
            cur=[m.group(1),int(m.group(3),16) if m.group(3) else None,0];blocks.append(cur);continue
        if s=='||' and cur: cur[2]+=1
    return blocks
def trace_counts(path):
    c=collections.Counter()
    with gzip.open(path,'rt',errors='replace') as f:
        for ln in f:
            if 'McodeInstructionBundle' in ln:
                i=ln.find('pc=0x'); j=i+5; k=j
                while k<len(ln) and ln[k] in '0123456789abcdefABCDEF': k+=1
                c[int(ln[j:k],16)]+=1
    return c
def block_runs(blocks,cnt):
    """per label: (first-bundle count, sum/nb, nb). Also checks pcs consistent."""
    r={}
    for lab,pc,nb in blocks:
        if nb==0: r[lab]=(0,0,0,pc);continue
        tot=sum(cnt.get(pc+8*k,0) for k in range(nb))
        r[lab]=(cnt.get(pc,0),tot/nb,nb,pc)
    return r
DUPS=set()
def parse_lines(path):
    d={}
    for ln in open(path):
        p=ln.rstrip('\n').split('\t')
        if p[0] in d: d[p[0]]=(d[p[0]][0],d[p[0]][1]+p[2:]); DUPS.add(p[0])
        else: d[p[0]]=(p[1],p[2:])
    return d
def parse_loc(L):
    parts=L.split('@')
    def one(x):
        fn,rest=x.rsplit(':',1); q=rest.split('.')
        return fn,int(q[0]),int(q[1]) if len(q)>1 else 0,(int(q[2]) if len(q)>2 and int(q[2])>0 else 1)
    inner=one(parts[0]); chain=[one(x) for x in parts[1:]]
    return inner,chain  # chain innermost-first callers
def parse_prof(path):
    """returns {topfunc:(total,head)}, body {(top, ctx tuple, off, disc):count}"""
    heads={};body={};stack=[]  # stack of (indent, ctx)
    top=None
    for ln in open(path):
        if not ln.strip() or ln.startswith('#'):continue
        if not ln.startswith(' '):
            n,t,h=ln.strip().rsplit(':',2); top=n;heads[n]=(int(t),int(h));stack=[(0,())];continue
        ind=len(ln)-len(ln.lstrip(' ')); s=ln.strip()
        while stack and stack[-1][0]>=ind: stack.pop()
        ctx=stack[-1][1] if stack else ()
        key,rest=s.split(': ',1)
        o,_,d=key.partition('.'); o=int(o); d=int(d) if d else 0
        if ':' in rest.split(' ')[0] or re.match(r'^[A-Za-z_]',rest):
            callee,tot=rest.split(' ')[0].rsplit(':',1)
            nctx=ctx+((o,d,callee),); stack.append((ind,nctx)); body[(top,nctx,'callsite')]=int(tot)
        else:
            body[(top,ctx,o,d)]=int(rest.split()[0])
    return heads,body
def c1(prog,out):
    r=BASE+'/'+prog+'/c1_inl/run/'
    blocks=parse_mcode(r+'m.aligned.mcode'); cnt=trace_counts(r+'m.log.gz'); runs=block_runs(blocks,cnt)
    lm=parse_lines(r+'lines.txt')
    # per top function entry
    mine={};mine_first={}
    ent={}
    for lab,(fn,locs) in lm.items():
        if lab in runs and lab==fn: ent[fn]=runs[lab][0]
    for lab,(fn,locs) in lm.items():
        if lab not in runs: continue
        f,avg,nb,pc=runs[lab]
        for L in locs:
            (ifn,off,base,dup),chain=parse_loc(L)
            ctx=tuple((o,d,callee) for (callee,(cf,o,d,_)) in [(None,None)] ) if False else None
            # chain innermost-first: [caller1@(off,disc), caller2...]; callee of chain[0] is ifn
            names=[ifn]+[c[0] for c in chain]  # names[0]=inner func, names[-1]=top
            top=names[-1]
            ctxl=[]
            for i in range(len(chain)-1,-1,-1):
                ctxl.append((chain[i][1],chain[i][2],names[i]))
            ctxk=tuple(ctxl)
            k=(top,ctxk,off,base)
            for D,v in ((mine,avg*dup),(mine_first,f*dup)):
                D[k]=max(D.get(k,0),v)
    heads,body=parse_prof(BASE+'/'+prog+'/prof_inl/'+prog+'.prof')
    bl=[(k,v) for k,v in body.items() if k[-1]!='callsite']
    nbad=0;nbad_first=0;rows=[]
    for k,v in bl:
        m=mine.get(k); mf=mine_first.get(k)
        if m is None: rows.append((k,v,None,None));nbad+=1;continue
        if round(m)!=v: nbad+=1
        if round(mf)!=v: nbad_first+=1
        rows.append((k,v,m,mf))
    missing=[k for k in mine if k not in dict(bl) and mine[k]>0]
    out.append(f'## C1 {prog}: profile entries {len(bl)}, mismatch vs (sum/nb)*dup: {nbad}, vs first-bundle*dup: {nbad_first}, my nonzero keys absent from profile: {len(missing)}')
    for k,v,m,mf in rows:
        if m is None or round(m)!=v: out.append(f'  MISMATCH {k}: prof={v} mine(avg)={m} mine(first)={mf}')
    for k in missing[:15]: out.append(f'  ABSENT {k}: mine={mine[k]}')
    for fn,(t,h) in heads.items():
        # total check: sum of all body in this top
        s=sum(v for kk,v in body.items() if kk[0]==fn and kk[-1]!='callsite')
        out.append(f'  head {fn}: total={t} sum_body={s} head={h} my_entries={ent.get(fn)}')
    return mine,runs
if __name__=='__main__':
    out=[]
    for p in sys.argv[1:]: c1(p,out)
    print('\n'.join(out))
