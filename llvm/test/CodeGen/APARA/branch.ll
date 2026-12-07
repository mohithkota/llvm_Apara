; Compare and branch, compare to a value (completion step 5, 2026-11-20): a signed compare becomes the sign of an
; overflow-safe difference tested against zero by the conditional branch; a compare producing 0/1 uses $cmov.
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t
; RUN: FileCheck %s --input-file=%t
; CHECK-LABEL: br:
; CHECK: ? ($i64) $r{{[0-9]+}} >= $goto br_bb2
; CHECK: $st ($i64) [$r4 + 0]
; CHECK: br_bb2:
; CHECK: $cmov ? ($i64) $r{{[0-9]+}} < $r1 $r{{[0-9]+}}
; CHECK: $return
define i64 @br(i64 %a, i64 %b, ptr %p) {
entry:
  %c = icmp slt i64 %a, %b
  br i1 %c, label %t, label %f
t:
  store i64 1, ptr %p
  br label %f
f:
  %u = icmp ugt i64 %a, 5
  %z = zext i1 %u to i64
  ret i64 %z
}
