#!/bin/bash
# run1.sh SRC : copy, add KERNEL comment markers around main's body (comments only), compile 1 with PLANNER=1
A=~/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros; O=$A/planner/unseen100; s=$1; p=$(basename $s .c); W=$O/$p; mkdir -p $W
python3 - $s $W/$p.c <<'PY'
import sys,re
s=open(sys.argv[1]).read(); m=re.search(r'int\s+main\s*\([^)]*\)\s*\{',s)
if m:
    body_start=m.end(); depth=1; i=body_start
    while i<len(s) and depth:
        depth+= {'{':1,'}':-1}.get(s[i],0); i+=1
    end=i-1; seg=s[body_start:end]; r=seg.rfind('return')
    cut=body_start+(r if r>=0 else len(seg))
    s=s[:body_start]+'\n    /* KERNEL BEGIN */\n'+s[body_start:cut]+'    /* KERNEL END */\n'+s[cut:]
open(sys.argv[2],'w').write(s)
PY
[ -f ${s%.c}.inputs.json ] && cp ${s%.c}.inputs.json $W/
PLANNER=1 bash $A/flow/compile.sh $W/$p.c $W/c1 > $W/c1.line 2>&1
