#!/bin/bash
# run_ruleA.sh TAG [LIST] : HIL hand programs, original C vs apara-c-convert (rule A), production flags of
# S6_baseline/rescore.sh, <= 2 jobs. Output baseline/runs_<TAG>/<prog>/{orig,conv}/ ; score with score_ruleA.py.
TAG=${1:?tag}; D=$(cd "$(dirname "$0")" && pwd); G=~/complier_hybrid/complier_hybrid_gates; H=$G/hil_hand_injection_ladder
B=~/llvm_src/build/bin; O=$D/runs_$TAG; mkdir -p $O
LIST=${2:-}; [ -z "$LIST" ] && LIST=$O/list.txt && cut -f3 $H/selection.tsv | grep -E '^(h|dg|dm)[0-9]' > $LIST
unset T1_LLVM_PACK T1_LEGACY_BUNDLER T1_LLC_PATH T1_PROFILE_DIR T1_PROFILE_LINES LLC_FLAGS CLANG_EXTRA T1_USELISTS
export T1_LLVM_BIN=$B T1_TIMEOUT=900 T1_DATAMAP_INPUTS=1 T1_VLOG_TICKS=50000000 T1_PROFILE_LINES=1
SW="-apara-swp -pipeliner-register-pressure=false -apara-swp-maxlive -apara-swp-spill-cost -apara-swp-l0-disjoint -apara-ifcvt-stores -apara-ifcvt-stores-ep=hybrid -apara-split-vectors -apara-max-vbw"
BE="-mllvm -apara-border-version -mllvm -apara-accum-plan -mllvm -apara-accum-plan-post -mllvm -apara-split-vectors -mllvm -apara-max-vbw -mllvm -apara-loop-reverse -mllvm -apara-jam-plan"
ST="-mllvm -gvn-pre-skip-iv-step -mllvm -apara-border-split -mllvm -apara-border-version-symbolic -mllvm -apara-border-bound-guard"
export CLANG_EXTRA="$BE $ST" LLC_FLAGS="$SW"
{ echo "tag=$TAG date=$(date -Is)"; echo "CLANG_EXTRA=$CLANG_EXTRA"; echo "LLC_FLAGS=$LLC_FLAGS"
  for b in clang-18 llc apara-c-convert; do echo "$b $(sha256sum $B/$b | cut -d' ' -f1)"; done
  echo "llvm_src $(git -C ~/llvm_src/llvm-project-18.1.3.src rev-parse HEAD) + uncommitted (branch apara-c-macros-20261205)"; } > $O/STAMP.txt
kern() { c=$1; a=$(grep -n "KERNEL BEGIN" $c | cut -d: -f1); b=$(grep -n "KERNEL END" $c | cut -d: -f1); m=$(grep -n "int main" $c | cut -d: -f1)
  python3 $G/stepsets/s1_2_2b/defects/opmix.py comp $2 $a $b $m 2>&1 | head -1; }
one() { p=$1; d=$O/$p; mkdir -p $d/orig/src $d/conv/src
  cp $H/testdata/$p/set1/src/$p.c $H/testdata/$p/set1/src/$p.inputs.json $d/orig/src/
  cp $H/testdata/$p/set1/src/$p.inputs.json $d/conv/src/
  timeout 300 $B/apara-c-convert $d/orig/src/$p.c -o $d/conv/src/$p.c -- --target=apara -O2 > $d/conv/convert.log 2>&1
  for v in orig conv; do timeout 1500 bash ~/llvm_frontend_complier/llvm_frontend/t1/t1run.sh $d/$v/src/$p.c $d/$v/run 2 > $d/$v/result.txt 2>&1
    kern $d/$v/src/$p.c $d/$v/run > $d/$v/kernel.txt; done; }
export -f one kern; export O H G B
xargs -P 2 -I{} bash -c 'one {}' < $LIST
echo "done $O"
