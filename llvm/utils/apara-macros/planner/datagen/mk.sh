#!/bin/bash
# mk.sh PROG NAME "DEFS" : build cand_NAME/PROG.c from PROG/tmpl.c with #defines, then runc.sh
A=/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/planner/datagen
P=$1; N=$2; mkdir -p $A/$P/cand_$N
{ for d in $3; do echo "#define $d 1"; done; cat $A/$P/tmpl.c; } > $A/$P/cand_$N/$P.c
bash $A/runc.sh $P $N
