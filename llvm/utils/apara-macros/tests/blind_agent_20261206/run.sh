#!/bin/bash
# usage: run.sh prog.c [env]
F=/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow
cd /home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/tests/blind_agent_20261206
for p in "$@"; do b=${p%.c}; o=$PWD/out_$b
 bash $F/compile.sh $p $o >$o.log 2>&1
 echo "$p: $(head -1 $o/result.txt 2>/dev/null | cut -c1-110) | $(python3 $F/align_audit.py $o/run 2>&1 | tail -1 | cut -c1-60)"
done
