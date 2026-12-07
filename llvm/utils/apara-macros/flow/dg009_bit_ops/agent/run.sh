#!/bin/bash
# run.sh N : compile, check, kernel
cd /home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow/dg009_bit_ops
cp -n dg009_bit_ops.inputs.json agent/v$1/
bash ../compile.sh agent/v$1/dg009_bit_ops.c agent/c2_v$1 && python3 ../check2.py c1 agent/c2_v$1 | tail -3 && python3 ../kernel2.py agent/c2_v$1/run agent/c2_v$1/src/dg009_bit_ops.c
