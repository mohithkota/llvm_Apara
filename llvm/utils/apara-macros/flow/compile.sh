#!/bin/bash
# compile.sh SRC.c OUTDIR [INPUTS.json] : one compile of the two-compile flow = t1run with the scorecard's production
# flags (S6_baseline/rescore.sh) + trace + line map; writes OUTDIR/{src,run,result.txt,kernel.txt,STAMP.txt}
SRC=$1; O=$2; IN=${3:-${SRC%.c}.inputs.json}; p=$(basename $SRC .c); G=~/complier_hybrid/complier_hybrid_gates; B=~/llvm_src/build/bin
mkdir -p $O/src; cp $SRC $O/src/$p.c; [ -f "$IN" ] && cp $IN $O/src/$p.inputs.json
unset T1_LLVM_PACK T1_LEGACY_BUNDLER T1_LLC_PATH T1_PROFILE_DIR T1_PROFILE_LINES LLC_FLAGS CLANG_EXTRA T1_USELISTS
export T1_LLVM_BIN=$B T1_TIMEOUT=900 T1_DATAMAP_INPUTS=1 T1_VLOG_TICKS=50000000 T1_PROFILE_LINES=1
# 2026-12-06: APARA is big-endian; word loads (ap_ld_be32 / be64) of uint16 / uint32 arrays give big-endian elements.
# The default gcc reference runs little-endian on the PC and mis-judges them -> always use the big-endian reference.
export APARA_REF_ENDIAN=${APARA_REF_ENDIAN:-big}
[ -n "${EST_PROFILE_DIR:-}" ] && export T1_PROFILE_DIR=$EST_PROFILE_DIR   # estimator study: rebuild with a sample profile
export LLC_FLAGS="-apara-swp -pipeliner-register-pressure=false -apara-swp-maxlive -apara-swp-spill-cost -apara-swp-l0-disjoint -apara-ifcvt-stores -apara-ifcvt-stores-ep=hybrid -apara-split-vectors -apara-max-vbw"
export CLANG_EXTRA="-mllvm -apara-border-version -mllvm -apara-accum-plan -mllvm -apara-accum-plan-post -mllvm -apara-split-vectors -mllvm -apara-max-vbw -mllvm -apara-loop-reverse -mllvm -apara-jam-plan -mllvm -gvn-pre-skip-iv-step -mllvm -apara-border-split -mllvm -apara-border-version-symbolic -mllvm -apara-border-bound-guard -mllvm -apara-line-map-inline -mllvm -apara-loop-cost-report ${XFLAGS:-}"
# 2026-12-06 kernel fix: -apara-line-map-inline adds call-site chains to lines.txt (debug info only; image md5 checked
# identical on m044) so flow/kernel_lines.py finds helper code by call site, not by name
{ echo "date=$(date -Is)"; echo "CLANG_EXTRA=$CLANG_EXTRA"; echo "LLC_FLAGS=$LLC_FLAGS"
  for b in clang-18 llc; do echo "$b $(sha256sum $B/$b | cut -d' ' -f1)"; done; } > $O/STAMP.txt
timeout 1500 bash ~/llvm_frontend_complier/llvm_frontend/t1/t1run.sh $O/src/$p.c $O/run 2 > $O/result.txt 2>&1
c=$O/src/$p.c; a=$(grep -n "KERNEL BEGIN" $c | cut -d: -f1); b=$(grep -n "KERNEL END" $c | cut -d: -f1); m=$(grep -n "int main" $c | cut -d: -f1)
python3 $(dirname $0)/opmix2.py comp $O/run $c 2>&1 | head -1 > $O/kernel.txt   # 2026-12-06 kernel fix (kernel_lines.py)
python3 $(dirname $0)/../report1.py $c $O/run --clang-flags "$CLANG_EXTRA" --json $O/report1.json > $O/REPORT1.md 2> $O/report1.err
# planner v0 (2026-12-06, apara-macros/planner, washed: APARA data only): PLANNER=1 writes the ranked plan next to the report
if [ -n "${PLANNER:-}" ] && [ -f $O/report1.json ]; then
  python3 $(dirname $0)/../diag1.py $O > $O/DIAG1.md 2>/dev/null
  python3 $(dirname $0)/../planner/planner.py plan $O $c > $O/PLANNER.md 2> $O/planner.err
fi
echo "$(head -1 $O/result.txt) | $(cat $O/kernel.txt)"
