#!/bin/bash
# build.sh IDX SRC
i=$1; src=$2; p=$(basename $src .c)
F=/home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow
V=$F/verify_profiler/new/$p; S=$F/compile.sh
mkdir -p $V/prof; cp $src $V/$p.c
if (( i % 2 == 1 )); then CF="-fno-unroll-loops"; else CF="-mllvm -force-vector-width=8"; fi
cd $V
XFLAGS="-mllvm -apara-line-map-inline" timeout 900 bash $S $V/$p.c $V/c1_inl > $V/b1.log 2>&1
python3 ~/complier_hybrid/complier_hybrid_gates/ipb/llvm/apara_profile.py $V/c1_inl/run $V/c1_inl/run/lines.txt $V/prof/$p.prof > $V/b2.log 2>&1
EST_PROFILE_DIR=$V/prof XFLAGS="$CF -mllvm -print-machine-bfi -mllvm -sample-profile-use-profi" timeout 900 bash $S $V/$p.c $V/with_prof > $V/b3.log 2>&1
XFLAGS="$CF" timeout 900 bash $S $V/$p.c $V/no_prof > $V/b4.log 2>&1
echo done $p
