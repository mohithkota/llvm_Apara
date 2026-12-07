; Calling convention (completion step 5, 2026-11-20): arguments 1-4 in $r2..$r5, the rest on the stack above the
; return frame ([SP+8], [SP+16], ...), result in $r1; FP = $r26 saved at [SP+0]; no callee-saved registers.
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t
; RUN: FileCheck %s --input-file=%t
; CHECK-LABEL: callee:
; CHECK: $st ($i64) [$r27 + 0] $r26
; CHECK-DAG: $ld ($i64) $r{{[0-9]+}} [$r26 + 16]
; CHECK-DAG: $ld ($i64) $r{{[0-9]+}} [$r26 + 8]
; CHECK: * $r1 ($i64)
; CHECK: $return
; CHECK-LABEL: caller:
; CHECK-DAG: + $r3 ($i64) $r0 2
; CHECK-DAG: + $r4 ($i64) $r0 3
; CHECK-DAG: + $r5 ($i64) $r0 4
; CHECK-DAG: $st ($i64) [$r27 + 16] $r{{[0-9]+}}
; CHECK-DAG: $st ($i64) [$r27 + 8] $r{{[0-9]+}}
; CHECK: $call callee
; CHECK: + $r1 ($i64) $r1 1
; CHECK: $return
define i64 @callee(i64 %a, i64 %b, i64 %c, i64 %d, i64 %e, i64 %f) noinline {
  %s1 = add i64 %a, %f
  %s2 = mul i64 %s1, %e
  ret i64 %s2
}
define i64 @caller(i64 %x) {
  %r = call i64 @callee(i64 %x, i64 2, i64 3, i64 4, i64 5, i64 6)
  %r2 = add i64 %r, 1
  ret i64 %r2
}
