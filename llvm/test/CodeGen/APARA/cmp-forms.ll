; IPB step 2 (2026-11-21): compares the branch can do directly (all six conditions against 0, ISA §6) and short
; unsigned forms when one operand is known non-negative (APARAISelLowering.cpp compareToZero).
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t
; RUN: FileCheck %s --input-file=%t
; CHECK-LABEL: lt1:
; CHECK-NOT: - $r
; CHECK-NOT: ^ $r
; CHECK: ? ($i64) $r2 {{<=|>}} 
define void @lt1(i64 %x, ptr %p) {
  %c = icmp slt i64 %x, 1
  br i1 %c, label %t, label %f
t:
  store i64 1, ptr %p
  br label %f
f:
  ret void
}
; CHECK-LABEL: gtm1:
; CHECK-NOT: ^ $r
; CHECK: ? ($i64) $r2 {{<|>=}} 
define void @gtm1(i64 %x, ptr %p) {
  %c = icmp sgt i64 %x, -1
  br i1 %c, label %t, label %f
t:
  store i64 1, ptr %p
  br label %f
f:
  ret void
}
; CHECK-LABEL: gt0:
; CHECK-NOT: - $r
; CHECK: ? ($i64) $r2 {{<=|>}}
define void @gt0(i64 %x, ptr %p) {
  %c = icmp sgt i64 %x, 0
  br i1 %c, label %t, label %f
t:
  store i64 1, ptr %p
  br label %f
f:
  ret void
}
; unsigned against a non-negative constant: ~a & (a - 5), two levels (one AND), no OR
; CHECK-LABEL: ugt5:
; CHECK: & $r
; CHECK-NOT: | $r
; CHECK: ? ($i64)
define void @ugt5(i64 %x, ptr %p) {
  %c = icmp ugt i64 %x, 5
  br i1 %c, label %t, label %f
t:
  store i64 1, ptr %p
  br label %f
f:
  ret void
}
