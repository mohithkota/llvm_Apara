; B2-B4: llc writes the final image -- the startup is packed, every bundle is widened to 8 slots ($null) when the
; image fits IMEM, and a function's address used as a value is resolved to its word address.
; RUN: llc -march=apara -O2 -apara-packetize -apara-post-sched -apara-image %s -o /dev/null -apara-mcode=%t 2>%t.err
; RUN: FileCheck %s --input-file=%t
; RUN: FileCheck %s --check-prefix=SIZE --input-file=%t.err

@fp = global ptr @f

define i64 @f(i64 %a) {
  %r = add i64 %a, 1
  ret i64 %r
}

define i32 @main() {
  %p = load ptr, ptr @fp
  %v = call i64 %p(i64 3)
  %t = trunc i64 %v to i32
  ret i32 %t
}
; CHECK:      apara_start:
; CHECK-NEXT: ||
; CHECK-NEXT:   $set $r1 0 {{[0-9]+$}}
; CHECK:      $call main
; CHECK:      $halt
; CHECK:      f:
; CHECK-NEXT: ||
; CHECK:        $null
; SIZE: llc image {{[0-9]+}} words
; SIZE-NOT: APARA image error
