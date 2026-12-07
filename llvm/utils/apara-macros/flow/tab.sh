#!/bin/bash
# tab.sh PROG : table of candidate | verdict | kernel ticks | IPB (from check2.txt + watch)
cd /home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow/planner5/$1
for d in v_*; do n=${d#v_}; k=$(grep "compile 2" $d/check2.txt | sed 's/.*kernel ticks //'); v=$(grep -o "CORRECT\|NOT CORRECT" $d/check2.txt|tail -1); echo "$n | $v | $k"; done
