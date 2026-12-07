; RUN: llc -march=apara -O2 -apara-ml-dot %s -o /dev/null -apara-mcode=%t
; RUN: FileCheck %s --check-prefix=DOT --input-file=%t
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t2
; RUN: FileCheck %s --check-prefix=OFF --input-file=%t2
; RUN: opt -mtriple=apara -passes=loop-vectorize -apara-ml-dot -S %s | FileCheck %s --check-prefix=LV
; ML $dot (ipb-ml-dot): the sum of products of two 8 x i8 vectors (both sign-extended) is one $dot; a running sum
; (acc + dot) becomes $dot $accumulate. Off (default): the reduction is expanded. With -apara-ml-dot the loop
; vectoriser prices reduce.add(mul(sext, sext)) as one instruction and picks 8 lanes for a scalar i8 dot loop.
; DOT: $dot $accumulate {{\$r[0-9]+}} ($vi8)
; OFF-NOT: $dot
; LV: vector.reduce.add.v8i32(<8 x i32>

define i32 @dot8(ptr %a, ptr %b, i32 %acc) {
  %va = load <8 x i8>, ptr %a, align 8
  %vb = load <8 x i8>, ptr %b, align 8
  %ea = sext <8 x i8> %va to <8 x i32>
  %eb = sext <8 x i8> %vb to <8 x i32>
  %m = mul nsw <8 x i32> %ea, %eb
  %r = call i32 @llvm.vector.reduce.add.v8i32(<8 x i32> %m)
  %s = add i32 %r, %acc
  ret i32 %s
}

@x = global [96 x i8] zeroinitializer, align 8
@y = global [96 x i8] zeroinitializer, align 8
define i32 @loop() {
entry:
  br label %body
body:
  %i = phi i64 [ 0, %entry ], [ %i1, %body ]
  %s = phi i32 [ 0, %entry ], [ %s1, %body ]
  %pa = getelementptr inbounds [96 x i8], ptr @x, i64 0, i64 %i
  %pb = getelementptr inbounds [96 x i8], ptr @y, i64 0, i64 %i
  %a = load i8, ptr %pa, align 1
  %b = load i8, ptr %pb, align 1
  %ea = sext i8 %a to i32
  %eb = sext i8 %b to i32
  %m = mul nsw i32 %ea, %eb
  %s1 = add nsw i32 %m, %s
  %i1 = add nuw nsw i64 %i, 1
  %c = icmp eq i64 %i1, 96
  br i1 %c, label %exit, label %body
exit:
  ret i32 %s1
}
declare i32 @llvm.vector.reduce.add.v8i32(<8 x i32>)
