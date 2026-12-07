; Hardware divide (completion step 5, 2026-11-20): signed / unsigned division with the operand type; remainder as
; a - (a / b) * b; 32-bit unsigned division zero-extends first.
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t
; RUN: FileCheck %s --input-file=%t
; CHECK-LABEL: div:
; CHECK-DAG: / [[UQ:\$r[0-9]+]] ($u64) $r2 $r3
; CHECK-DAG: / $r{{[0-9]+}} ($i64) $r2 $r3
; CHECK-DAG: * [[M:\$r[0-9]+]] ($i64) [[UQ]] $r3
; CHECK-DAG: - $r{{[0-9]+}} ($i64) $r2 [[M]]
; CHECK: $return
; CHECK-LABEL: div32:
; CHECK: / $r1 ($u64)
; CHECK: $return
define i64 @div(i64 %a, i64 %b) {
  %q = sdiv i64 %a, %b
  %r = urem i64 %a, %b
  %s = add i64 %q, %r
  ret i64 %s
}
define i32 @div32(i32 %a, i32 %b) {
  %q = udiv i32 %a, %b
  ret i32 %q
}
