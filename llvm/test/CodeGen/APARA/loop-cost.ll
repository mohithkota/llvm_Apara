; RUN: llc -march=apara -O2 -apara-loop-cost-report < %s -o /dev/null 2>&1 | FileCheck %s
; LOOP_ARRAY_MECHANISM.md step 1: the loop cost model is an analysis -- it reports one line per innermost loop
; (instructions, memory operations, carried chain, estimate, register pressure) and the final label of its header.
; CHECK: apara-loop-cost sum header=loop blocks=1 N={{[0-9]+}} M=1 D=0 Rec={{[0-9]+}} mii={{[0-9]+}} est={{[0-9]+}} pressure={{[0-9]+}}
; CHECK: apara-loop-label sum header=loop label=sum_bb{{[0-9]+}}
define i64 @sum(ptr %a, i64 %n) {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i1, %loop ]
  %s = phi i64 [ 0, %entry ], [ %s1, %loop ]
  %p = getelementptr i64, ptr %a, i64 %i
  %v = load i64, ptr %p
  %s1 = add i64 %s, %v
  %i1 = add i64 %i, 1
  %c = icmp ult i64 %i1, %n
  br i1 %c, label %loop, label %exit
exit:
  ret i64 %s1
}
