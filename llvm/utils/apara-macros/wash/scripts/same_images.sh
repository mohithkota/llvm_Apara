#!/bin/bash
# same_images.sh N OUT -- compile the first N programs of cov_train_list.txt with two builds (A = coverage build of the
# branch BEFORE the other targets were removed, B = APARA-only build) on the production path; compare image md5.
N=${1:-60}; OUT=${2:?out}; W=$(dirname $(dirname $(readlink -f $0)))
SW="-apara-swp -pipeliner-register-pressure=false -apara-swp-maxlive -apara-swp-spill-cost -apara-swp-l0-disjoint -apara-ifcvt-stores -apara-ifcvt-stores-ep=hybrid -apara-split-vectors -apara-max-vbw"
BE="-mllvm -apara-border-version -mllvm -apara-accum-plan -mllvm -apara-accum-plan-post -mllvm -apara-split-vectors -mllvm -apara-max-vbw -mllvm -apara-loop-reverse -mllvm -apara-jam-plan"
ST="-mllvm -gvn-pre-skip-iv-step -mllvm -apara-border-split -mllvm -apara-border-version-symbolic -mllvm -apara-border-bound-guard"
export T1_COMPILE_ONLY=1 T1_TOOL_TIMEOUT=600 CLANG_EXTRA="$BE $ST" LLC_FLAGS="$SW"
same=0; diff=0; fail=0
for f in $(head -$N $W/cov_train_list.txt); do k=$(echo $f | md5sum | cut -c1-10); mkdir -p $OUT/$k
  for b in A B; do B=$([ $b = A ] && echo ~/llvm_src/build_wash_cov/bin || echo ~/llvm_src/build_wash/bin)
    T1_LLVM_BIN=$B timeout 900 bash ~/llvm_frontend_complier/llvm_frontend/t1/t1run.sh $f $OUT/$k/$b 2 > $OUT/$k/$b.txt 2>&1 || true; done
  a=$(md5sum < $OUT/$k/A/m.aligned.mcode 2>/dev/null); c=$(md5sum < $OUT/$k/B/m.aligned.mcode 2>/dev/null)
  if [ -z "$a" ] && [ -z "$c" ]; then fail=$((fail+1)); elif [ "$a" = "$c" ]; then same=$((same+1)); else diff=$((diff+1)); echo "DIFF $f"; fi
done
echo "identical $same  different $diff  both-failed $fail"
