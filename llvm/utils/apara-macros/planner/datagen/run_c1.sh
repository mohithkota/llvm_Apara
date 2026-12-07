#!/bin/bash
cd /home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/planner/datagen
for n in "$@"; do PLANNER=1 bash /home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow/compile.sh $n/$n.c $n/c1 > $n/c1.log 2>&1; done
