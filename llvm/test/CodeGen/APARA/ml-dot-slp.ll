; RUN: opt -mtriple=apara -passes=slp-vectorizer -apara-ml-dot -S %s | FileCheck %s --check-prefix=ON
; RUN: opt -mtriple=apara -passes=slp-vectorizer -S %s | FileCheck %s --check-prefix=OFF
; ML $dot in straight-line code (ipb-ml-dot, SLPVectorizer getMulAccReductionCosts): 8 unrolled products of
; sign-extended bytes added together. SLP prices reduce.add(mul(sext, sext)) as one multiply-accumulate reduction
; (TTI: one $dot) and vectorises it when the 8-byte loads are aligned; without the switch the 8 x i32 ext / mul make
; it unprofitable. (Unaligned bytes would be split into byte loads on APARA, so SLP correctly keeps them scalar.)
; ON: mul nsw <8 x i32>
; ON: vector.reduce.add.v8i32
; OFF-NOT: vector.reduce.add
define i32 @dot8(ptr %a, ptr %b, i32 %acc) {
  %pa0 = getelementptr inbounds i8, ptr %a, i64 0
  %pb0 = getelementptr inbounds i8, ptr %b, i64 0
  %a0 = load i8, ptr %pa0, align 8
  %b0 = load i8, ptr %pb0, align 8
  %ea0 = sext i8 %a0 to i32
  %eb0 = sext i8 %b0 to i32
  %m0 = mul nsw i32 %ea0, %eb0
  %s0 = add nsw i32 %m0, %acc
  %pa1 = getelementptr inbounds i8, ptr %a, i64 1
  %pb1 = getelementptr inbounds i8, ptr %b, i64 1
  %a1 = load i8, ptr %pa1, align 1
  %b1 = load i8, ptr %pb1, align 1
  %ea1 = sext i8 %a1 to i32
  %eb1 = sext i8 %b1 to i32
  %m1 = mul nsw i32 %ea1, %eb1
  %s1 = add nsw i32 %m1, %s0
  %pa2 = getelementptr inbounds i8, ptr %a, i64 2
  %pb2 = getelementptr inbounds i8, ptr %b, i64 2
  %a2 = load i8, ptr %pa2, align 1
  %b2 = load i8, ptr %pb2, align 1
  %ea2 = sext i8 %a2 to i32
  %eb2 = sext i8 %b2 to i32
  %m2 = mul nsw i32 %ea2, %eb2
  %s2 = add nsw i32 %m2, %s1
  %pa3 = getelementptr inbounds i8, ptr %a, i64 3
  %pb3 = getelementptr inbounds i8, ptr %b, i64 3
  %a3 = load i8, ptr %pa3, align 1
  %b3 = load i8, ptr %pb3, align 1
  %ea3 = sext i8 %a3 to i32
  %eb3 = sext i8 %b3 to i32
  %m3 = mul nsw i32 %ea3, %eb3
  %s3 = add nsw i32 %m3, %s2
  %pa4 = getelementptr inbounds i8, ptr %a, i64 4
  %pb4 = getelementptr inbounds i8, ptr %b, i64 4
  %a4 = load i8, ptr %pa4, align 1
  %b4 = load i8, ptr %pb4, align 1
  %ea4 = sext i8 %a4 to i32
  %eb4 = sext i8 %b4 to i32
  %m4 = mul nsw i32 %ea4, %eb4
  %s4 = add nsw i32 %m4, %s3
  %pa5 = getelementptr inbounds i8, ptr %a, i64 5
  %pb5 = getelementptr inbounds i8, ptr %b, i64 5
  %a5 = load i8, ptr %pa5, align 1
  %b5 = load i8, ptr %pb5, align 1
  %ea5 = sext i8 %a5 to i32
  %eb5 = sext i8 %b5 to i32
  %m5 = mul nsw i32 %ea5, %eb5
  %s5 = add nsw i32 %m5, %s4
  %pa6 = getelementptr inbounds i8, ptr %a, i64 6
  %pb6 = getelementptr inbounds i8, ptr %b, i64 6
  %a6 = load i8, ptr %pa6, align 1
  %b6 = load i8, ptr %pb6, align 1
  %ea6 = sext i8 %a6 to i32
  %eb6 = sext i8 %b6 to i32
  %m6 = mul nsw i32 %ea6, %eb6
  %s6 = add nsw i32 %m6, %s5
  %pa7 = getelementptr inbounds i8, ptr %a, i64 7
  %pb7 = getelementptr inbounds i8, ptr %b, i64 7
  %a7 = load i8, ptr %pa7, align 1
  %b7 = load i8, ptr %pb7, align 1
  %ea7 = sext i8 %a7 to i32
  %eb7 = sext i8 %b7 to i32
  %m7 = mul nsw i32 %ea7, %eb7
  %s7 = add nsw i32 %m7, %s6
  ret i32 %s7
}
