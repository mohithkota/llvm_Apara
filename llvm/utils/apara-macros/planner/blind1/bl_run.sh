#!/bin/bash
# bl_run.sh PROG NAME : compile blind1/PROG/NAME.c, check2 vs the ORIGINAL program's c1 (unseen100), kernel ticks
A=/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros; B=$A/planner/blind1; P=$1; N=$2
full=$(ls -d $A/planner/unseen100/${P}_*/ | head -1); full=${full%/}; pn=$(basename $full)
W=$B/$P/v_$N; mkdir -p $W/tmp; cp $B/$P/$N.c $W/tmp/$pn.c
bash $A/flow/compile.sh $W/tmp/$pn.c $W > $W.log 2>&1
python3 $A/flow/check2.py $full/c1 $W > $W.check 2>&1
echo "$P $N | $(head -1 $W/result.txt | cut -c1-60) | $(tail -1 $W.check | cut -c1-80) | $(python3 $A/flow/kernel2.py $W/run $W/src/$pn.c 2>&1 | head -1)"
