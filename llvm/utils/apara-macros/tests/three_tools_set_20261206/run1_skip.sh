#!/bin/bash
# like run1.sh but skips a cell another worker already started (its .log exists)
T=/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/tests/three_tools_set_20261206
exec $T/run1.sh "$1" "$2"
