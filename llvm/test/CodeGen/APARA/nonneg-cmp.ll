; IPB phase (2026-11-21), -apara-nonneg-cmp (APARANonNegCmp.cpp): a 64-bit unsigned compare of two values proven
; non-negative across blocks becomes (a - b) tested against 0 -- one subtraction and the branch -- instead of the
; 4-operation borrow chain. The counter below runs through a web of phis (re-entered inner loop): ValueTracking and
; SCEV alone cannot bound it; the optimistic web proof can (phi / add nsw / sub nuw, non-negative leaves).
; A compare whose operand may be negative (an argument) keeps the borrow chain.
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t0
; RUN: FileCheck %s --check-prefix=OFF --input-file=%t0
; RUN: llc -march=apara -O2 -apara-nonneg-cmp %s -o /dev/null -apara-mcode=%t1
; RUN: FileCheck %s --check-prefix=ON --input-file=%t1
; OFF-LABEL: web:
; OFF: & $r
; OFF: web_bb
; ON-LABEL: web:
; ON-NOT: & $r
; ON-NOT: | $r
; ON-LABEL: arg:
; ON: & $r
; ON: | $r
define i64 @web(ptr %p, i64 %lim) {
entry:
  br label %outer
outer:
  %i = phi i64 [ 0, %entry ], [ %i.next, %outer.latch ]
  %bound = sub nuw nsw i64 100, %i
  br label %inner
inner:
  %j = phi i64 [ %i, %outer ], [ %j.next, %inner ]
  %j.next = add nuw nsw i64 %j, 1
  %a = getelementptr i64, ptr %p, i64 %j
  store i64 %j, ptr %a
  %c = icmp ult i64 %j.next, %bound
  %i.next = add nuw nsw i64 %i, 1
  br i1 %c, label %inner, label %outer.latch
outer.latch:
  %d = icmp ugt i64 %i.next, 97
  br i1 %d, label %exit, label %outer
exit:
  ret i64 %j.next
}
define i64 @arg(i64 %a, i64 %b, ptr %p) {
entry:
  %c = icmp ult i64 %a, %b
  br i1 %c, label %t, label %f
t:
  store i64 1, ptr %p
  br label %f
f:
  ret i64 0
}
