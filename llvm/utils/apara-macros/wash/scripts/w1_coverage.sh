#!/bin/bash
# w1_coverage.sh LIST OUT [JOBS] -- W1 executed-line map of the LLVM wash.
# Compiles every program of LIST with the gcov-instrumented wash build (~/llvm_src/build_wash_cov) on the PRODUCTION
# path (t1run.sh, production flags of baseline/run_ruleA.sh), compile only (T1_COMPILE_ONLY=1: no simulation).
# The .gcda counters accumulate in the build tree; w1_gcov_report.py then turns them into executed lines per file.
LIST=${1:?list}; OUT=${2:?out}; J=${3:-8}
CB=~/llvm_src/build_wash_cov
mkdir -p $OUT
SW="-apara-swp -pipeliner-register-pressure=false -apara-swp-maxlive -apara-swp-spill-cost -apara-swp-l0-disjoint -apara-ifcvt-stores -apara-ifcvt-stores-ep=hybrid -apara-split-vectors -apara-max-vbw"
BE="-mllvm -apara-border-version -mllvm -apara-accum-plan -mllvm -apara-accum-plan-post -mllvm -apara-split-vectors -mllvm -apara-max-vbw -mllvm -apara-loop-reverse -mllvm -apara-jam-plan"
ST="-mllvm -gvn-pre-skip-iv-step -mllvm -apara-border-split -mllvm -apara-border-version-symbolic -mllvm -apara-border-bound-guard"
unset T1_LLVM_PACK T1_LEGACY_BUNDLER T1_LLC_PATH T1_PROFILE_DIR T1_PROFILE_LINES T1_USELISTS
export T1_LLVM_BIN=$CB/bin T1_COMPILE_ONLY=1 T1_TOOL_TIMEOUT=600 CLANG_EXTRA="$BE $ST" LLC_FLAGS="$SW"
{ echo "date=$(date -Is) list=$LIST"; echo "CLANG_EXTRA=$CLANG_EXTRA"; echo "LLC_FLAGS=$LLC_FLAGS"
  echo "wash $(git -C ~/llvm_src/llvm-wash rev-parse HEAD)"; } > $OUT/STAMP.txt
one() { f=$1; k=$(echo "$f" | md5sum | cut -c1-10); d=$OUT/runs/$k; mkdir -p $d; echo "$f" > $d/src.txt
  timeout 900 bash ~/llvm_frontend_complier/llvm_frontend/t1/t1run.sh "$f" $d/run 2 > $d/result.txt 2>&1
  echo "$? $f" >> $OUT/status.txt; }
export -f one; export OUT
xargs -P $J -I{} bash -c 'one "{}"' < $LIST
echo "done $(wc -l < $OUT/status.txt) programs; exit codes:"; cut -d' ' -f1 $OUT/status.txt | sort | uniq -c
