; RUN: opt -mtriple=apara -passes='default<O2>' -apara-jam-plan -apara-jam-plan-trace -S %s -o /dev/null 2>&1 | FileCheck %s --check-prefix=TRACE
; RUN: opt -mtriple=apara -passes='default<O2>' -S %s -o /dev/null -apara-jam-plan-trace 2>&1 | FileCheck %s --check-prefix=OFF --allow-empty
; APARAJamPlan (-apara-jam-plan): unroll-and-jam before the vectoriser when copies share inner-loop loads.
; jam(): for p { a = 0; for q a += (in[p] - w1[q]) * w2[q]; out[p] = a; } -- the w1/w2 loads are shared by the copies;
;   per term 3 ALU ops, 2 shared loads: memory-bound (0.5 bundles), F = 2 -> 0.375: jammed.
; nogain(): for q { s = 0; for p s += in[p] * w2[q]; } -- 2 ALU ops, 1 shared load: balanced, jamming gains nothing.
; TRACE: apara-jam jam {{.*}} Ns 0 Np 3 Ms 2 Mp 0 {{.*}} -> F 2 {{.*}} JAMMED
; TRACE: apara-jam nogain {{.*}} -> F 1 {{.*}} (no gain)
; OFF-NOT: apara-jam
; Source (clang --target=apara -O2 -Xclang -disable-llvm-passes):
;   int in[64]; short w1[32], w2[32]; int out[64], out2[32];
;   void jam(void) { for (int p = 0; p < 64; p++) { int a = 0; for (int q = 0; q < 32; q++) a += (in[p] - w1[q]) * w2[q]; out[p] = a; } }
;   void nogain(void) { for (int q = 0; q < 32; q++) { int s = 0; for (int p = 0; p < 64; p++) s += in[p] * w2[q]; out2[q] = s; } }
target datalayout = "E-m:e-p:64:64-i64:64-n8:16:32:64-S64"
target triple = "apara"

@in = dso_local global [64 x i32] zeroinitializer, align 8
@w1 = dso_local global [32 x i16] zeroinitializer, align 8
@w2 = dso_local global [32 x i16] zeroinitializer, align 8
@out = dso_local global [64 x i32] zeroinitializer, align 8
@out2 = dso_local global [32 x i32] zeroinitializer, align 8

; Function Attrs: nounwind
define dso_local void @jam() #0 {
entry:
  %p = alloca i32, align 4
  %cleanup.dest.slot = alloca i32, align 4
  %a = alloca i32, align 4
  %q = alloca i32, align 4
  call void @llvm.lifetime.start.p0(i64 4, ptr %p) #2
  store i32 0, ptr %p, align 4, !tbaa !3
  br label %for.cond

for.cond:                                         ; preds = %for.inc12, %entry
  %0 = load i32, ptr %p, align 4, !tbaa !3
  %cmp = icmp slt i32 %0, 64
  br i1 %cmp, label %for.body, label %for.cond.cleanup

for.cond.cleanup:                                 ; preds = %for.cond
  store i32 2, ptr %cleanup.dest.slot, align 4
  call void @llvm.lifetime.end.p0(i64 4, ptr %p) #2
  br label %for.end14

for.body:                                         ; preds = %for.cond
  call void @llvm.lifetime.start.p0(i64 4, ptr %a) #2
  store i32 0, ptr %a, align 4, !tbaa !3
  call void @llvm.lifetime.start.p0(i64 4, ptr %q) #2
  store i32 0, ptr %q, align 4, !tbaa !3
  br label %for.cond1

for.cond1:                                        ; preds = %for.inc, %for.body
  %1 = load i32, ptr %q, align 4, !tbaa !3
  %cmp2 = icmp slt i32 %1, 32
  br i1 %cmp2, label %for.body4, label %for.cond.cleanup3

for.cond.cleanup3:                                ; preds = %for.cond1
  store i32 5, ptr %cleanup.dest.slot, align 4
  call void @llvm.lifetime.end.p0(i64 4, ptr %q) #2
  br label %for.end

for.body4:                                        ; preds = %for.cond1
  %2 = load i32, ptr %p, align 4, !tbaa !3
  %idxprom = sext i32 %2 to i64
  %arrayidx = getelementptr inbounds [64 x i32], ptr @in, i64 0, i64 %idxprom
  %3 = load i32, ptr %arrayidx, align 4, !tbaa !3
  %4 = load i32, ptr %q, align 4, !tbaa !3
  %idxprom5 = sext i32 %4 to i64
  %arrayidx6 = getelementptr inbounds [32 x i16], ptr @w1, i64 0, i64 %idxprom5
  %5 = load i16, ptr %arrayidx6, align 2, !tbaa !7
  %conv = sext i16 %5 to i32
  %sub = sub nsw i32 %3, %conv
  %6 = load i32, ptr %q, align 4, !tbaa !3
  %idxprom7 = sext i32 %6 to i64
  %arrayidx8 = getelementptr inbounds [32 x i16], ptr @w2, i64 0, i64 %idxprom7
  %7 = load i16, ptr %arrayidx8, align 2, !tbaa !7
  %conv9 = sext i16 %7 to i32
  %mul = mul nsw i32 %sub, %conv9
  %8 = load i32, ptr %a, align 4, !tbaa !3
  %add = add nsw i32 %8, %mul
  store i32 %add, ptr %a, align 4, !tbaa !3
  br label %for.inc

for.inc:                                          ; preds = %for.body4
  %9 = load i32, ptr %q, align 4, !tbaa !3
  %inc = add nsw i32 %9, 1
  store i32 %inc, ptr %q, align 4, !tbaa !3
  br label %for.cond1, !llvm.loop !9

for.end:                                          ; preds = %for.cond.cleanup3
  %10 = load i32, ptr %a, align 4, !tbaa !3
  %11 = load i32, ptr %p, align 4, !tbaa !3
  %idxprom10 = sext i32 %11 to i64
  %arrayidx11 = getelementptr inbounds [64 x i32], ptr @out, i64 0, i64 %idxprom10
  store i32 %10, ptr %arrayidx11, align 4, !tbaa !3
  call void @llvm.lifetime.end.p0(i64 4, ptr %a) #2
  br label %for.inc12

for.inc12:                                        ; preds = %for.end
  %12 = load i32, ptr %p, align 4, !tbaa !3
  %inc13 = add nsw i32 %12, 1
  store i32 %inc13, ptr %p, align 4, !tbaa !3
  br label %for.cond, !llvm.loop !11

for.end14:                                        ; preds = %for.cond.cleanup
  ret void
}

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.start.p0(i64 immarg, ptr nocapture) #1

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.end.p0(i64 immarg, ptr nocapture) #1

; Function Attrs: nounwind
define dso_local void @nogain() #0 {
entry:
  %q = alloca i32, align 4
  %cleanup.dest.slot = alloca i32, align 4
  %s = alloca i32, align 4
  %p = alloca i32, align 4
  call void @llvm.lifetime.start.p0(i64 4, ptr %q) #2
  store i32 0, ptr %q, align 4, !tbaa !3
  br label %for.cond

for.cond:                                         ; preds = %for.inc9, %entry
  %0 = load i32, ptr %q, align 4, !tbaa !3
  %cmp = icmp slt i32 %0, 32
  br i1 %cmp, label %for.body, label %for.cond.cleanup

for.cond.cleanup:                                 ; preds = %for.cond
  store i32 2, ptr %cleanup.dest.slot, align 4
  call void @llvm.lifetime.end.p0(i64 4, ptr %q) #2
  br label %for.end11

for.body:                                         ; preds = %for.cond
  call void @llvm.lifetime.start.p0(i64 4, ptr %s) #2
  store i32 0, ptr %s, align 4, !tbaa !3
  call void @llvm.lifetime.start.p0(i64 4, ptr %p) #2
  store i32 0, ptr %p, align 4, !tbaa !3
  br label %for.cond1

for.cond1:                                        ; preds = %for.inc, %for.body
  %1 = load i32, ptr %p, align 4, !tbaa !3
  %cmp2 = icmp slt i32 %1, 64
  br i1 %cmp2, label %for.body4, label %for.cond.cleanup3

for.cond.cleanup3:                                ; preds = %for.cond1
  store i32 5, ptr %cleanup.dest.slot, align 4
  call void @llvm.lifetime.end.p0(i64 4, ptr %p) #2
  br label %for.end

for.body4:                                        ; preds = %for.cond1
  %2 = load i32, ptr %p, align 4, !tbaa !3
  %idxprom = sext i32 %2 to i64
  %arrayidx = getelementptr inbounds [64 x i32], ptr @in, i64 0, i64 %idxprom
  %3 = load i32, ptr %arrayidx, align 4, !tbaa !3
  %4 = load i32, ptr %q, align 4, !tbaa !3
  %idxprom5 = sext i32 %4 to i64
  %arrayidx6 = getelementptr inbounds [32 x i16], ptr @w2, i64 0, i64 %idxprom5
  %5 = load i16, ptr %arrayidx6, align 2, !tbaa !7
  %conv = sext i16 %5 to i32
  %mul = mul nsw i32 %3, %conv
  %6 = load i32, ptr %s, align 4, !tbaa !3
  %add = add nsw i32 %6, %mul
  store i32 %add, ptr %s, align 4, !tbaa !3
  br label %for.inc

for.inc:                                          ; preds = %for.body4
  %7 = load i32, ptr %p, align 4, !tbaa !3
  %inc = add nsw i32 %7, 1
  store i32 %inc, ptr %p, align 4, !tbaa !3
  br label %for.cond1, !llvm.loop !12

for.end:                                          ; preds = %for.cond.cleanup3
  %8 = load i32, ptr %s, align 4, !tbaa !3
  %9 = load i32, ptr %q, align 4, !tbaa !3
  %idxprom7 = sext i32 %9 to i64
  %arrayidx8 = getelementptr inbounds [32 x i32], ptr @out2, i64 0, i64 %idxprom7
  store i32 %8, ptr %arrayidx8, align 4, !tbaa !3
  call void @llvm.lifetime.end.p0(i64 4, ptr %s) #2
  br label %for.inc9

for.inc9:                                         ; preds = %for.end
  %10 = load i32, ptr %q, align 4, !tbaa !3
  %inc10 = add nsw i32 %10, 1
  store i32 %inc10, ptr %q, align 4, !tbaa !3
  br label %for.cond, !llvm.loop !13

for.end11:                                        ; preds = %for.cond.cleanup
  ret void
}

attributes #0 = { nounwind "frame-pointer"="all" "no-builtins" "no-trapping-math"="true" "stack-protector-buffer-size"="8" }
attributes #1 = { nocallback nofree nosync nounwind willreturn memory(argmem: readwrite) }
attributes #2 = { nounwind }

!llvm.module.flags = !{!0, !1}
!llvm.ident = !{!2}

!0 = !{i32 1, !"wchar_size", i32 4}
!1 = !{i32 7, !"frame-pointer", i32 2}
!2 = !{!"clang version 18.1.3 (/home/mohithkota/llvm_src/llvm-project-18.1.3.src/clang 52a03640a45b890a6b8c3678566e811e26c9b8f1)"}
!3 = !{!4, !4, i64 0}
!4 = !{!"int", !5, i64 0}
!5 = !{!"omnipotent char", !6, i64 0}
!6 = !{!"Simple C/C++ TBAA"}
!7 = !{!8, !8, i64 0}
!8 = !{!"short", !5, i64 0}
!9 = distinct !{!9, !10}
!10 = !{!"llvm.loop.mustprogress"}
!11 = distinct !{!11, !10}
!12 = distinct !{!12, !10}
!13 = distinct !{!13, !10}
