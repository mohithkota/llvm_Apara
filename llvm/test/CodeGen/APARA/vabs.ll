; Q4: per-lane absolute value of a 64-bit vector is one `$abs` (before: lanes went through the stack frame).
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t
; RUN: FileCheck %s --input-file=%t

@a8 = global <8 x i8> zeroinitializer
@a32 = global <2 x i32> zeroinitializer

define void @abs8() {
; CHECK-LABEL: abs8:
; CHECK: $abs $r{{[0-9]+}} ($vi8) $r{{[0-9]+}}
; CHECK-NOT: [$r26 + -
; CHECK: $return
  %v = load <8 x i8>, ptr @a8
  %r = call <8 x i8> @llvm.abs.v8i8(<8 x i8> %v, i1 false)
  store <8 x i8> %r, ptr @a8
  ret void
}

define void @abs32() {
; CHECK-LABEL: abs32:
; CHECK: $abs $r{{[0-9]+}} ($vi32) $r{{[0-9]+}}
  %v = load <2 x i32>, ptr @a32
  %r = call <2 x i32> @llvm.abs.v2i32(<2 x i32> %v, i1 false)
  store <2 x i32> %r, ptr @a32
  ret void
}

define i64 @scalar(i64 %x) {
; the scalar $abs is wrong on 64-bit values (ISA notes): scalar abs must not use it
; CHECK-LABEL: scalar:
; CHECK-NOT: $abs
; CHECK: $return
  %r = call i64 @llvm.abs.i64(i64 %x, i1 false)
  ret i64 %r
}
declare <8 x i8> @llvm.abs.v8i8(<8 x i8>, i1)
declare <2 x i32> @llvm.abs.v2i32(<2 x i32>, i1)
declare i64 @llvm.abs.i64(i64, i1)
