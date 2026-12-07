; RUN: opt -passes=loop-vectorize -force-vector-width=1 -force-vector-interleave=2 -prefer-inloop-reductions -S %s | FileCheck %s
; LLVM 18 fix (ipb-ml-dot, LoopVectorize tryToBlend): with in-loop reductions and a scalar-VF (interleave-only) plan,
; the select of a conditional sum must stay -- before the fix `sum += x` ran even when the condition was false.
; CHECK: vector.body:
; CHECK: select i1
; CHECK: add i32
define i32 @condsum(ptr %p, i32 %n) {
entry:
  br label %body
body:
  %i = phi i32 [ 0, %entry ], [ %i1, %latch ]
  %s = phi i32 [ 0, %entry ], [ %s1, %latch ]
  %pi = getelementptr inbounds i32, ptr %p, i32 %i
  %x = load i32, ptr %pi, align 4
  %c = icmp sgt i32 %x, 0
  br i1 %c, label %then, label %latch
then:
  %add = add nsw i32 %x, %s
  br label %latch
latch:
  %s1 = phi i32 [ %add, %then ], [ %s, %body ]
  %i1 = add nuw nsw i32 %i, 1
  %e = icmp eq i32 %i1, %n
  br i1 %e, label %exit, label %body
exit:
  ret i32 %s1
}
