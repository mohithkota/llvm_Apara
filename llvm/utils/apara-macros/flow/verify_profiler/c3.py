import os
CTRL=os.environ.get('CTRL','est_real')
import sys,re,hashlib
from vp import *
for p in sys.argv[1:]:
    a=BASE+'/'+p+'/'+(sys.argv[0] and CTRL)+'/run/';b=BASE+'/'+p+'/bfi_inl_real/run/'
    ra=parse_mcode(a+'m.aligned.mcode');rb=parse_mcode(b+'m.aligned.mcode')
    ta=sum(trace_counts(a+'m.log.gz').values());tb=sum(trace_counts(b+'m.log.gz').values())
    ba=sum(x[2] for x in ra);bb=sum(x[2] for x in rb)
    same=open(a+'m.aligned.mcode').read()==open(b+'m.aligned.mcode').read()
    # compare ignoring labels/pc comments
    norm=lambda f:[re.sub(r'//.*','',l).strip() for l in open(f)]
    na,nb=norm(a+'m.aligned.mcode'),norm(b+'m.aligned.mcode')
    import difflib
    ndiff=sum(1 for l in difflib.unified_diff(na,nb,lineterm='',n=0) if l[:1] in '+-' and l[:3] not in('+++','---'))
    st=lambda d:open(BASE+'/'+p+'/'+d+'/STAMP.txt').read().split('CLANG_EXTRA=')[1].split('\n')[0] if 'CLANG_EXTRA=' in open(BASE+'/'+p+'/'+d+'/STAMP.txt').read() else '?'
    print(f'{p}: est_real bundles={ba} ticks={ta} | bfi_inl_real bundles={bb} ticks={tb} ({100*(tb-ta)/ta:+.1f}%) | byte-identical={same} diff-lines(ignoring pc comments)={ndiff}')
    fa=st(CTRL);fb=st('bfi_inl_real')
    sa=set(fa.split(' -mllvm '));sb=set(fb.split(' -mllvm '))
    print('   flags only in control:',sa-sb,' only in bfi:',sb-sa)
