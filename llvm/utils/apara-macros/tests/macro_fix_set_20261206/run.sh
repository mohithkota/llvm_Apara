#!/bin/bash
# run.sh NAME MODE : MODE on (fixes default on) | off (-apara-vcast-widen-fix=false -apara-macro-memops=false)
T=/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/tests/macro_fix_set_20261206; A=$T/../..
n=$1; m=$2; O=$T/out/$m/$n; mkdir -p $O
X=; [ "$m" = off ] && X="-mllvm -apara-vcast-widen-fix=false -mllvm -apara-macro-memops=false"
XFLAGS="$X" timeout 1200 bash $A/flow/compile.sh $T/progs/$n.c $O > $O.log 2>&1
r=$(head -1 $O/result.txt | cut -d' ' -f1-2); md=$(md5sum < $O/run/m.mcode 2>/dev/null | cut -c1-10)
echo -e "$n\t$m\t$r\t${md:-none}"
