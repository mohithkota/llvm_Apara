#!/bin/bash
# run1.sh SRC CFG : one cell (program x setting) of the three-tools trust matrix
P=/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros; T=$P/tests/three_tools_set_20261206
s=$1; c=$2; p=$(basename $s .c)
case $c in
 c1) X="";; mv) X="-mllvm -apara-misaligned-vload";; fvw4) X="-mllvm -force-vector-width=4";;
 wg) X="-mllvm -apara-word-gather";; dot) X="-mllvm -apara-ml-dot";; fvi1) X="-mllvm -force-vector-interleave=1";;
 k1) X="-mllvm -apara-accum-plan-max=1";; k4) X="-mllvm -apara-accum-plan-max=4";; own) X="-mllvm -apara-accum-owns-scalar";; bic) X="-mllvm -apara-branch-ic1";; pil) X="-mllvm -lv-no-aggressive-il-scalar-pred";; pab) X="-mllvm -lv-no-aggressive-il-scalar-pred -mllvm -apara-accum-branch-k1";;
esac
O=$T/out/$p/$c; mkdir -p $T/out/$p
# atomic claim (two workers share the job list): the first mkdir wins, the other skips
[ -e $O.done ] && exit 0
mkdir $O.claim 2>/dev/null || exit 0
XFLAGS="$X" timeout 3000 bash $P/flow/compile.sh $s $O > $O.log 2>&1
echo done > $O.done
