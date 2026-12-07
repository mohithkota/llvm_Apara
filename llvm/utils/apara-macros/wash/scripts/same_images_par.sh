#!/bin/bash
# same_images_par.sh OUT [JOBS] [N] -- parallel version of same_images.sh (same flags, same A/B builds, same comparison):
# compile the first N (default: all) programs of cov_train_list.txt with A = build_wash_cov (before the wash) and
# B = build_wash (washed), compare the image md5. Writes OUT/result.txt and prints the totals.
OUT=${1:?out}; J=${2:-8}; W=$(dirname $(dirname $(readlink -f $0))); N=${3:-$(wc -l < $W/cov_train_list.txt)}
SW="$(sed -n 's/^SW="\(.*\)"$/\1/p' $W/scripts/same_images.sh)"
BE="$(sed -n 's/^BE="\(.*\)"$/\1/p' $W/scripts/same_images.sh)"
ST="$(sed -n 's/^ST="\(.*\)"$/\1/p' $W/scripts/same_images.sh)"
export T1_COMPILE_ONLY=1 T1_TOOL_TIMEOUT=600 CLANG_EXTRA="$BE $ST" LLC_FLAGS="$SW" OUT
one() { f=$1; k=$(echo $f | md5sum | cut -c1-10); mkdir -p $OUT/$k
  for b in A B; do B=$([ $b = A ] && echo ~/llvm_src/build_wash_cov/bin || echo ~/llvm_src/build_wash/bin)
    T1_LLVM_BIN=$B timeout 900 bash ~/llvm_frontend_complier/llvm_frontend/t1/t1run.sh $f $OUT/$k/$b 2 > $OUT/$k/$b.txt 2>&1 || true; done
  a=$(md5sum < $OUT/$k/A/m.aligned.mcode 2>/dev/null); c=$(md5sum < $OUT/$k/B/m.aligned.mcode 2>/dev/null)
  if [ -z "$a" ] && [ -z "$c" ]; then echo "FAIL $f"; elif [ "$a" = "$c" ]; then echo "SAME $f"; else echo "DIFF $f"; fi
  rm -rf $OUT/$k/A $OUT/$k/B   # keep only the logs (disk)
}
export -f one
head -$N $W/cov_train_list.txt | xargs -P $J -I{} bash -c 'one {}' > $OUT/result.txt
echo "identical $(grep -c ^SAME $OUT/result.txt)  different $(grep -c ^DIFF $OUT/result.txt)  both-failed $(grep -c ^FAIL $OUT/result.txt)"
