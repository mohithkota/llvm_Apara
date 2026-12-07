; B1 bundle packing: independent instructions share a bundle; a RAW chain does not; nothing follows $return.
; RUN: llc -march=apara -O2 -apara-packetize -apara-post-sched %s -o /dev/null -apara-mcode=%t
; RUN: FileCheck %s --input-file=%t

define i64 @indep(i64 %a, i64 %b) {
; CHECK-LABEL: indep:
; CHECK:      ||
; CHECK-NEXT:   $st ($i64) [$r27 + 0] $r26
; CHECK-NEXT:   + $r{{[0-9]+}} ($i64) $r{{[0-9]+}} 1
; CHECK-NEXT:   + $r{{[0-9]+}} ($i64) $r{{[0-9]+}} 2
; CHECK-NEXT: ;
  %x = add i64 %a, 1
  %y = add i64 %b, 2
  %r = mul i64 %x, %y
  ret i64 %r
}

define i64 @chain(i64 %a) {
; CHECK-LABEL: chain:
; CHECK:      ||
; CHECK-NEXT:   $st ($i64) [$r27 + 0] $r26
; CHECK-NEXT:   + [[R:\$r[0-9]+]] ($i64) $r{{[0-9]+}} 1
; CHECK-NEXT: ;
; CHECK:        * $r{{[0-9]+}} ($i64) [[R]] [[R]]
  %x = add i64 %a, 1
  %r = mul i64 %x, %x
  ret i64 %r
}
