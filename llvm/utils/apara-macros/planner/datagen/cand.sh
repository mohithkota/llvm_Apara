#!/bin/bash
# cand.sh PROG NAME : compile PROG/NAME.c -> PROG/v_NAME, check2 vs PROG/c1, watch
cd /home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/planner/datagen; P=$1; N=$2
bash /home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow/compile.sh $P/$N.c $P/v_$N > $P/v_$N.log 2>&1
python3 /home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow/check2.py $P/c1 $P/v_$N > $P/check_$N.txt 2>&1
bash /home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow/watch.sh $P/v_$N > $P/watch_$N.txt 2>&1
echo "$P $N: $(cat $P/v_$N.log | tail -1) | $(tail -1 $P/check_$N.txt)"
