; Q3: a vector + - * with a splat of a run-time scalar uses `$replicate` (the scalar register's low lane in every
; lane) instead of building the splat through the stack; a splat on the left of - and a constant splat do not.
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t
; RUN: FileCheck %s --input-file=%t

@a8 = global <8 x i8> zeroinitializer
@a16 = global <4 x i16> zeroinitializer
@a32 = global <2 x i32> zeroinitializer

define void @addx(i8 %x) {
; CHECK-LABEL: addx:
; CHECK: $v + $r{{[0-9]+}} ($vi8) $r{{[0-9]+}} $r{{[0-9]+}} $replicate
; CHECK-NOT: [$r26 + -
; CHECK: $return
  %v = load <8 x i8>, ptr @a8
  %i = insertelement <8 x i8> poison, i8 %x, i64 0
  %s = shufflevector <8 x i8> %i, <8 x i8> poison, <8 x i32> zeroinitializer
  %r = add <8 x i8> %v, %s
  store <8 x i8> %r, ptr @a8
  ret void
}

define void @subx(i16 %x) {
; CHECK-LABEL: subx:
; CHECK: $v - $r{{[0-9]+}} ($vi16) $r{{[0-9]+}} $r{{[0-9]+}} $replicate
  %v = load <4 x i16>, ptr @a16
  %i = insertelement <4 x i16> poison, i16 %x, i64 0
  %s = shufflevector <4 x i16> %i, <4 x i16> poison, <4 x i32> zeroinitializer
  %r = sub <4 x i16> %v, %s
  store <4 x i16> %r, ptr @a16
  ret void
}

define void @subrev(i16 %x) {
; CHECK-LABEL: subrev:
; CHECK-NOT: $replicate
; CHECK: $return
  %v = load <4 x i16>, ptr @a16
  %i = insertelement <4 x i16> poison, i16 %x, i64 0
  %s = shufflevector <4 x i16> %i, <4 x i16> poison, <4 x i32> zeroinitializer
  %r = sub <4 x i16> %s, %v
  store <4 x i16> %r, ptr @a16
  ret void
}

define void @mulc() {
; CHECK-LABEL: mulc:
; CHECK-NOT: $replicate
; CHECK: $v * $r{{[0-9]+}} ($vi32)
  %v = load <2 x i32>, ptr @a32
  %r = mul <2 x i32> %v, <i32 7, i32 7>
  store <2 x i32> %r, ptr @a32
  ret void
}
