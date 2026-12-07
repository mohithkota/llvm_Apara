cd /home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow/dg001_hist_clamp
N=$1
python3 agent/mk.py $N agent/k$N.c || exit 1
bash ../compile.sh agent/v$N/dg001_hist_clamp.c agent/c2_v$N 2>&1 | tail -3
python3 ../check2.py c1 agent/c2_v$N 2>&1 | tail -2
python3 ../kernel2.py agent/c2_v$N/run agent/c2_v$N/src/dg001_hist_clamp.c 2>&1 | tail -3
