#!/bin/bash
# cc1_same.sh -- rebuild clang, regenerate the driver commands for 8 APARA flag sets, compare with the baseline.
cd ~/llvm_src/build_wash && timeout 3000 ~/llvm_src/venv/bin/ninja -j10 clang > bq.log 2>&1 || { grep -E ' error:' bq.log | sed 's#.*/llvm-wash/##' | sort -u | head -15; exit 1; }
D=$HOME/llvm_src/wash_baseline; cd $D; B=~/llvm_src/build_wash/bin/clang
X="-mllvm -apara-border-version -mllvm -apara-accum-plan -mllvm -gvn-pre-skip-iv-step"
for v in "-O2 -c" "-O2 -S" "-O2 -S -emit-llvm" "-O1 -c" "-Os -c" "-O2 -fsyntax-only" "-O2 -g -c" "-O2 -E"; do
  $B --target=apara $v $X -### t.c 2>&1 | grep -v '^clang version\|^Target:\|^Thread model\|^InstalledDir\|^Build config' | sed "s#/tmp/[^ \"]*##g; s#$D##g"
done > now.txt
cmp -s base.txt now.txt && echo "cc1 commands IDENTICAL" || { echo "cc1 commands DIFFER"; diff base.txt now.txt | head -10; }
