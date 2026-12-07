; IPB Target 1a (2026-11-21), -apara-typed-test (APARAOptTypedTest.cpp): a cast that only feeds a branch is folded into
; the branch's test type (`? ($i32) x`) -- only when x's upper bits are provably zero or a sign extension (the
; simulator's branch Sign_Extend_64 keeps the upper bits when the narrow sign bit is 0).
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t0
; RUN: FileCheck %s --check-prefix=OFF --input-file=%t0
; RUN: llc -march=apara -O2 -apara-typed-test %s -o /dev/null -apara-mcode=%t1
; RUN: FileCheck %s --check-prefix=ON --input-file=%t1
; (a clean-source fold is checked on real programs; in plain IR the DAG already drops clean casts)
; unclean source: a 64-bit add of two arguments -> the cast stays
; OFF-LABEL: unclean:
; OFF: $cast ($i64) $r{{[0-9]+}} ($i32)
; ON-LABEL: unclean:
; ON: $cast ($i64) $r{{[0-9]+}} ($i32)
; ON: ? ($i64)
define void @unclean(i64 %a, i64 %b, ptr %p) {
  %s = add i64 %a, %b
  %t = trunc i64 %s to i32
  %c = icmp slt i32 %t, 0
  br i1 %c, label %y, label %n
y:
  store i64 1, ptr %p
  br label %n
n:
  ret void
}
