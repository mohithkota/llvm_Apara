cd /home/mohithkota/llvm_src/llvm-project-18.1.3.src/llvm/utils/apara-macros/flow/verify_profiler/new
for p in "$@"; do ln -sfn prof $p/prof_inl; ln -sfn with_prof $p/bfi_inl_real; ln -sfn no_prof $p/est_real; done
export VBASE=$PWD
cd ..
for p in "$@"; do echo "######## $p"; head -c 300 new/$p/with_prof/result.txt; echo; 
python3 vp.py $p 2>&1 | head -12; python3 c2.py $p 2>&1 | head -12; CTRL=no_prof python3 c3.py $p 2>&1|head -3; done
