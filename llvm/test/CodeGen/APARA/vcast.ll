; vector $cast (2026-11-19): widening to a register pair (first register = first half of the lanes), narrowing from
; a pair; no lane goes through the stack frame.
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t
; RUN: FileCheck %s --input-file=%t

@b8 = global <8 x i8> zeroinitializer
@h16 = global <8 x i16> zeroinitializer
@w16 = global <4 x i16> zeroinitializer
@h32 = global <4 x i32> zeroinitializer

define void @sext8() {
; CHECK-LABEL: sext8:
; CHECK: $cast ($vi16) $r{{[0-9]+}} ($vi8) $r{{[0-9]+}}
; CHECK-NOT: [$r26 + -
; CHECK: $return
  %v = load <8 x i8>, ptr @b8
  %w = sext <8 x i8> %v to <8 x i16>
  store <8 x i16> %w, ptr @h16
  ret void
}

define void @zext16() {
; CHECK-LABEL: zext16:
; CHECK: $cast ($vu32) $r{{[0-9]+}} ($vu16) $r{{[0-9]+}}
  %v = load <4 x i16>, ptr @w16
  %w = zext <4 x i16> %v to <4 x i32>
  store <4 x i32> %w, ptr @h32
  ret void
}

define void @trunc16() {
; CHECK-LABEL: trunc16:
; CHECK: $cast ($vi8) $r{{[0-9]+}} ($vi16) $r{{[0-9]+}}
; CHECK-NOT: [$r26 + -
; CHECK: $return
  %v = load <8 x i16>, ptr @h16
  %n = trunc <8 x i16> %v to <8 x i8>
  store <8 x i8> %n, ptr @b8
  ret void
}
