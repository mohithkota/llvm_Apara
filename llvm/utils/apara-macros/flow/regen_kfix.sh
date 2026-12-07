#!/bin/bash
# regen_kfix.sh C1DIR : redo kernel.txt, REPORT1.md/report1.json, DIAG1.md with the 2026-12-06 kernel fix (no compile);
# old files kept as *.pre_kfix
A=/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros; O=$1; c=$(ls $O/src/*.c 2>/dev/null | head -1)
[ -f "$c" ] && [ -f $O/run/lines.txt ] || { echo "skip $O"; exit 0; }
for f in kernel.txt REPORT1.md report1.json DIAG1.md; do [ -f $O/$f ] && [ ! -f $O/$f.pre_kfix ] && cp -p $O/$f $O/$f.pre_kfix; done
CF=$(grep '^CLANG_EXTRA=' $O/STAMP.txt 2>/dev/null | cut -d= -f2-)
python3 $A/flow/opmix2.py comp $O/run $c 2>&1 | head -1 > $O/kernel.txt
python3 $A/report1.py $c $O/run --clang-flags "$CF" --json $O/report1.json > $O/REPORT1.md 2> $O/report1.err
python3 $A/diag1.py $O > $O/DIAG1.md 2>/dev/null
echo "$O: $(cat $O/kernel.txt.pre_kfix 2>/dev/null | grep -oE 'kernel ticks [0-9]+') -> $(grep -oE 'kernel ticks [0-9]+' $O/kernel.txt)"
