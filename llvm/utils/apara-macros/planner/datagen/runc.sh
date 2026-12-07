#!/bin/bash
# runc.sh PROG CAND : compile PROG/cand_CAND/PROG.c (written by hand), check2 vs PROG/c1, watch
A=/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros
P=$1; N=$2; D=$A/planner/datagen/$P; V=$D/cand_$N
bash $A/flow/compile.sh $V/$P.c $V/c2 > $V/compile.log 2>&1
python3 $A/flow/check2.py $D/c1 $V/c2 > $V/check2.txt 2>&1
bash $A/flow/watch.sh $V/c2 > $D/watch_$N.txt 2>&1
echo "$P $N: $(tail -1 $V/compile.log | cut -c1-150) || $(tail -1 $V/check2.txt | cut -c1-150)"
