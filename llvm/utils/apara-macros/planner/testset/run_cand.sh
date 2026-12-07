#!/bin/bash
# run_cand.sh prog cand : compiles W/cand.c into W/cand/ , check2 vs W/c1, watch
A=/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros
W=$A/planner/testset/$1; c=$2
bash $A/flow/compile.sh $W/$c.c $W/$c > $W/$c.log 2>&1; tail -1 $W/$c.log
python3 $A/planner/testset/check3.py $W/c1 $W/$c 2>&1 | tail -3 | tee $W/check_$c.txt
bash $A/flow/watch.sh $W/$c > $W/watch_$c.txt 2>&1
