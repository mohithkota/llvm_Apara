#!/bin/bash
# run1.sh name  (uses T1_NOPOLICY if file contains noinline)
T=/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/tests/blind2_agent_20261206
n=$1; f=$T/progs/$n.c
if grep -q __attribute__ $f; then export T1_NOPOLICY=1; fi
bash /home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow/compile.sh $f $T/out/$n > $T/out/$n.log 2>&1
v=$(head -1 $T/out/$n/result.txt 2>/dev/null)
a=$(python3 /home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow/align_audit.py $T/out/$n/run 2>&1 | tail -1)
echo "$n | $v | $a" | tee -a $T/summary.txt
