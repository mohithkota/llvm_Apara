#!/bin/bash
# run1.sh PROG CFG : one cell of the dev matrix
P=/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros; M=$P/planner/blind1/matrix; p=$1; c=$2
case $c in
 c1) X="";; mv) X="-mllvm -apara-misaligned-vload";;
 mvc) X="-mllvm -apara-misaligned-vload -mllvm -apara-misaligned-vload-cost";;
 fvw4) X="-mllvm -force-vector-width=4";; fvw4mv) X="-mllvm -force-vector-width=4 -mllvm -apara-misaligned-vload";;
 wg) X="-mllvm -apara-word-gather";; dot) X="-mllvm -apara-ml-dot";; fvi1) X="-mllvm -force-vector-interleave=1";;
esac
O=$M/$p/$c; mkdir -p $M/$p
XFLAGS="$X" timeout 2400 bash $P/flow/compile.sh $P/planner/unseen100/$p/c1/src/$p.c $O > $O.log 2>&1
echo done > $O.done
