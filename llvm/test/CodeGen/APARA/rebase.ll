; RUN: llc -march=apara -O2 -apara-rebase -apara-rebase-pool=0 %s -o /dev/null -apara-mcode=%t
; RUN: FileCheck %s --check-prefix=REB --input-file=%t
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t2
; RUN: FileCheck %s --check-prefix=OFF --input-file=%t2
; L1 (APARARebase.cpp): a loop reading 16 rows (offsets 0..1920) from one pointer: the offsets beyond imm10 are kept
; in constant registers ([p + rK]); L1 turns them into [p_j + imm] with p_j = p + 511 j. Forced here with a pool of
; 0 (the real rule needs register pressure above 28).
; REB-NOT: $set {{\$r[0-9]+}} 0 640
; REB: + [[B1:\$r[0-9]+]] ($i64) {{\$r[0-9]+}} 511
; REB: $ld ($u32) {{\$r[0-9]+}} {{\[}}[[B1]] + 1]
; REB-NOT: $set {{\$r[0-9]+}} 0 640
; OFF: $set {{\$r[0-9]+}} 0 640
define i32 @f(ptr %a, i64 %n) {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i1, %loop ]
  %s = phi i32 [ 0, %entry ], [ %s16, %loop ]
  %base = mul i64 %i, 2048
  %p = getelementptr i8, ptr %a, i64 %base
  %q0 = getelementptr i8, ptr %p, i64 0
  %v0 = load i32, ptr %q0
  %s1 = add i32 %s, %v0
  %q1 = getelementptr i8, ptr %p, i64 128
  %v1 = load i32, ptr %q1
  %s2 = add i32 %s1, %v1
  %q2 = getelementptr i8, ptr %p, i64 256
  %v2 = load i32, ptr %q2
  %s3 = add i32 %s2, %v2
  %q3 = getelementptr i8, ptr %p, i64 384
  %v3 = load i32, ptr %q3
  %s4 = add i32 %s3, %v3
  %q4 = getelementptr i8, ptr %p, i64 512
  %v4 = load i32, ptr %q4
  %s5 = add i32 %s4, %v4
  %q5 = getelementptr i8, ptr %p, i64 640
  %v5 = load i32, ptr %q5
  %s6 = add i32 %s5, %v5
  %q6 = getelementptr i8, ptr %p, i64 768
  %v6 = load i32, ptr %q6
  %s7 = add i32 %s6, %v6
  %q7 = getelementptr i8, ptr %p, i64 896
  %v7 = load i32, ptr %q7
  %s8 = add i32 %s7, %v7
  %q8 = getelementptr i8, ptr %p, i64 1024
  %v8 = load i32, ptr %q8
  %s9 = add i32 %s8, %v8
  %q9 = getelementptr i8, ptr %p, i64 1152
  %v9 = load i32, ptr %q9
  %s10 = add i32 %s9, %v9
  %q10 = getelementptr i8, ptr %p, i64 1280
  %v10 = load i32, ptr %q10
  %s11 = add i32 %s10, %v10
  %q11 = getelementptr i8, ptr %p, i64 1408
  %v11 = load i32, ptr %q11
  %s12 = add i32 %s11, %v11
  %q12 = getelementptr i8, ptr %p, i64 1536
  %v12 = load i32, ptr %q12
  %s13 = add i32 %s12, %v12
  %q13 = getelementptr i8, ptr %p, i64 1664
  %v13 = load i32, ptr %q13
  %s14 = add i32 %s13, %v13
  %q14 = getelementptr i8, ptr %p, i64 1792
  %v14 = load i32, ptr %q14
  %s15 = add i32 %s14, %v14
  %q15 = getelementptr i8, ptr %p, i64 1920
  %v15 = load i32, ptr %q15
  %s16 = add i32 %s15, %v15
  %i1 = add i64 %i, 1
  %c = icmp ult i64 %i1, %n
  br i1 %c, label %loop, label %exit
exit:
  ret i32 %s16
}
