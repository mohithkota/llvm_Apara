#!/bin/bash
# watch.sh OUTDIR : the watcher record of one compiled version (OUTDIR from compile.sh): one line per metric.
# total ticks + PASS line, kernel ticks / instructions / IPB (macro code counted), executed kernel instruction mix by
# class (loads, stores, branches, $dot, $pack, $slice, $cmov, $vreduce, casts, ALU ...), spills, static bundles.
O=$1; p=$(basename $O/src/*.c .c); c=$O/src/$p.c; G=~/complier_hybrid/complier_hybrid_gates
echo "result: $(head -1 $O/result.txt | cut -c1-120)"
echo "kernel: $(python3 $(dirname $0)/kernel2.py $O/run $c 2>&1 | head -1)"
a=$(grep -n "KERNEL BEGIN" $c | cut -d: -f1); b=$(grep -n "KERNEL END" $c | cut -d: -f1); m=$(grep -n "int main" $c | cut -d: -f1)
echo "mix:"; python3 $(dirname $0)/opmix2.py comp $O/run $c 2>&1 | tail -n +2 | head -14
echo "static bundles: $(grep -c '^||' $O/run/m.mcode)   spills (llc stats): $(grep -o '[0-9]* regalloc *- Number of spill slots allocated' $O/run/llc.err | awk '{print $1}')"
