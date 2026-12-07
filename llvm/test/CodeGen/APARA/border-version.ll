; RUN: opt -mtriple=apara -passes='default<O2>' -apara-border-version -apara-border-version-trace -S %s -o /dev/null 2>&1 | FileCheck %s --check-prefix=TRACE
; RUN: opt -mtriple=apara -passes='default<O2>' -apara-border-version -S %s -o - | FileCheck %s --check-prefix=IR
; RUN: opt -mtriple=apara -passes='default<O2>' -S %s -o - | FileCheck %s --check-prefix=OFF
; APARABorderVersion (-apara-border-version): padding checks that depend on the outer counters (y, x) and on the inner
; tap counters (ky, kx) are proven uniform for interior pixels by a counter-range guard at the top of the outer body;
; the guarded copy has them folded away. A run-time bound (conv_rt) has no constant midpoint: left alone.
; Source: int img[16][16], out[16][16]; conv(): for y, x { for ky { iy = y+ky-1; if (iy<0||iy>=16) continue;
;   for kx { ix = x+kx-1; if (ix<0||ix>=16) continue; acc += img[iy][ix]; } } out[y][x] = acc; }
; TRACE: apara-border conv loop {{.*}} -> version
; TRACE-NOT: apara-border conv_rt loop {{.*}} -> version
; IR-LABEL: define {{.*}} @conv(
; IR: !apara.border.guard
; IR-LABEL: define {{.*}} @conv_rt(
; IR-NOT: !apara.border.guard
; IR: ret void
; OFF-NOT: !apara.border.guard
target datalayout = "E-m:e-p:64:64-i64:64-n8:16:32:64-S64"
target triple = "apara"

@img = dso_local global [16 x [16 x i32]] zeroinitializer, align 8
@out = dso_local global [16 x [16 x i32]] zeroinitializer, align 8
@rows = dso_local global i32 0, align 4

; Function Attrs: nounwind
define dso_local void @conv() #0 {
entry:
  %y = alloca i32, align 4
  %cleanup.dest.slot = alloca i32, align 4
  %x = alloca i32, align 4
  %acc = alloca i32, align 4
  %ky = alloca i32, align 4
  %iy = alloca i32, align 4
  %kx = alloca i32, align 4
  %ix = alloca i32, align 4
  call void @llvm.lifetime.start.p0(i64 4, ptr %y) #2
  store i32 0, ptr %y, align 4, !tbaa !3
  br label %for.cond

for.cond:                                         ; preds = %for.inc41, %entry
  %0 = load i32, ptr %y, align 4, !tbaa !3
  %cmp = icmp slt i32 %0, 16
  br i1 %cmp, label %for.body, label %for.cond.cleanup

for.cond.cleanup:                                 ; preds = %for.cond
  store i32 2, ptr %cleanup.dest.slot, align 4
  call void @llvm.lifetime.end.p0(i64 4, ptr %y) #2
  br label %for.end44

for.body:                                         ; preds = %for.cond
  call void @llvm.lifetime.start.p0(i64 4, ptr %x) #2
  store i32 0, ptr %x, align 4, !tbaa !3
  br label %for.cond1

for.cond1:                                        ; preds = %for.inc37, %for.body
  %1 = load i32, ptr %x, align 4, !tbaa !3
  %cmp2 = icmp slt i32 %1, 16
  br i1 %cmp2, label %for.body4, label %for.cond.cleanup3

for.cond.cleanup3:                                ; preds = %for.cond1
  store i32 5, ptr %cleanup.dest.slot, align 4
  call void @llvm.lifetime.end.p0(i64 4, ptr %x) #2
  br label %for.end40

for.body4:                                        ; preds = %for.cond1
  call void @llvm.lifetime.start.p0(i64 4, ptr %acc) #2
  store i32 0, ptr %acc, align 4, !tbaa !3
  call void @llvm.lifetime.start.p0(i64 4, ptr %ky) #2
  store i32 0, ptr %ky, align 4, !tbaa !3
  br label %for.cond5

for.cond5:                                        ; preds = %for.inc29, %for.body4
  %2 = load i32, ptr %ky, align 4, !tbaa !3
  %cmp6 = icmp slt i32 %2, 3
  br i1 %cmp6, label %for.body8, label %for.cond.cleanup7

for.cond.cleanup7:                                ; preds = %for.cond5
  store i32 8, ptr %cleanup.dest.slot, align 4
  call void @llvm.lifetime.end.p0(i64 4, ptr %ky) #2
  br label %for.end32

for.body8:                                        ; preds = %for.cond5
  call void @llvm.lifetime.start.p0(i64 4, ptr %iy) #2
  %3 = load i32, ptr %y, align 4, !tbaa !3
  %4 = load i32, ptr %ky, align 4, !tbaa !3
  %add = add nsw i32 %3, %4
  %sub = sub nsw i32 %add, 1
  store i32 %sub, ptr %iy, align 4, !tbaa !3
  %5 = load i32, ptr %iy, align 4, !tbaa !3
  %cmp9 = icmp slt i32 %5, 0
  br i1 %cmp9, label %if.then, label %lor.lhs.false

lor.lhs.false:                                    ; preds = %for.body8
  %6 = load i32, ptr %iy, align 4, !tbaa !3
  %cmp10 = icmp sge i32 %6, 16
  br i1 %cmp10, label %if.then, label %if.end

if.then:                                          ; preds = %lor.lhs.false, %for.body8
  store i32 10, ptr %cleanup.dest.slot, align 4
  br label %cleanup26

if.end:                                           ; preds = %lor.lhs.false
  call void @llvm.lifetime.start.p0(i64 4, ptr %kx) #2
  store i32 0, ptr %kx, align 4, !tbaa !3
  br label %for.cond11

for.cond11:                                       ; preds = %for.inc, %if.end
  %7 = load i32, ptr %kx, align 4, !tbaa !3
  %cmp12 = icmp slt i32 %7, 3
  br i1 %cmp12, label %for.body14, label %for.cond.cleanup13

for.cond.cleanup13:                               ; preds = %for.cond11
  store i32 11, ptr %cleanup.dest.slot, align 4
  call void @llvm.lifetime.end.p0(i64 4, ptr %kx) #2
  br label %for.end

for.body14:                                       ; preds = %for.cond11
  call void @llvm.lifetime.start.p0(i64 4, ptr %ix) #2
  %8 = load i32, ptr %x, align 4, !tbaa !3
  %9 = load i32, ptr %kx, align 4, !tbaa !3
  %add15 = add nsw i32 %8, %9
  %sub16 = sub nsw i32 %add15, 1
  store i32 %sub16, ptr %ix, align 4, !tbaa !3
  %10 = load i32, ptr %ix, align 4, !tbaa !3
  %cmp17 = icmp slt i32 %10, 0
  br i1 %cmp17, label %if.then20, label %lor.lhs.false18

lor.lhs.false18:                                  ; preds = %for.body14
  %11 = load i32, ptr %ix, align 4, !tbaa !3
  %cmp19 = icmp sge i32 %11, 16
  br i1 %cmp19, label %if.then20, label %if.end21

if.then20:                                        ; preds = %lor.lhs.false18, %for.body14
  store i32 13, ptr %cleanup.dest.slot, align 4
  br label %cleanup

if.end21:                                         ; preds = %lor.lhs.false18
  %12 = load i32, ptr %iy, align 4, !tbaa !3
  %idxprom = sext i32 %12 to i64
  %arrayidx = getelementptr inbounds [16 x [16 x i32]], ptr @img, i64 0, i64 %idxprom
  %13 = load i32, ptr %ix, align 4, !tbaa !3
  %idxprom22 = sext i32 %13 to i64
  %arrayidx23 = getelementptr inbounds [16 x i32], ptr %arrayidx, i64 0, i64 %idxprom22
  %14 = load i32, ptr %arrayidx23, align 4, !tbaa !3
  %15 = load i32, ptr %acc, align 4, !tbaa !3
  %add24 = add nsw i32 %15, %14
  store i32 %add24, ptr %acc, align 4, !tbaa !3
  store i32 0, ptr %cleanup.dest.slot, align 4
  br label %cleanup

cleanup:                                          ; preds = %if.end21, %if.then20
  call void @llvm.lifetime.end.p0(i64 4, ptr %ix) #2
  %cleanup.dest = load i32, ptr %cleanup.dest.slot, align 4
  switch i32 %cleanup.dest, label %unreachable [
    i32 0, label %cleanup.cont
    i32 13, label %for.inc
  ]

cleanup.cont:                                     ; preds = %cleanup
  br label %for.inc

for.inc:                                          ; preds = %cleanup.cont, %cleanup
  %16 = load i32, ptr %kx, align 4, !tbaa !3
  %inc = add nsw i32 %16, 1
  store i32 %inc, ptr %kx, align 4, !tbaa !3
  br label %for.cond11, !llvm.loop !7

for.end:                                          ; preds = %for.cond.cleanup13
  store i32 0, ptr %cleanup.dest.slot, align 4
  br label %cleanup26

cleanup26:                                        ; preds = %for.end, %if.then
  call void @llvm.lifetime.end.p0(i64 4, ptr %iy) #2
  %cleanup.dest27 = load i32, ptr %cleanup.dest.slot, align 4
  switch i32 %cleanup.dest27, label %unreachable [
    i32 0, label %cleanup.cont28
    i32 10, label %for.inc29
  ]

cleanup.cont28:                                   ; preds = %cleanup26
  br label %for.inc29

for.inc29:                                        ; preds = %cleanup.cont28, %cleanup26
  %17 = load i32, ptr %ky, align 4, !tbaa !3
  %inc30 = add nsw i32 %17, 1
  store i32 %inc30, ptr %ky, align 4, !tbaa !3
  br label %for.cond5, !llvm.loop !9

for.end32:                                        ; preds = %for.cond.cleanup7
  %18 = load i32, ptr %acc, align 4, !tbaa !3
  %19 = load i32, ptr %y, align 4, !tbaa !3
  %idxprom33 = sext i32 %19 to i64
  %arrayidx34 = getelementptr inbounds [16 x [16 x i32]], ptr @out, i64 0, i64 %idxprom33
  %20 = load i32, ptr %x, align 4, !tbaa !3
  %idxprom35 = sext i32 %20 to i64
  %arrayidx36 = getelementptr inbounds [16 x i32], ptr %arrayidx34, i64 0, i64 %idxprom35
  store i32 %18, ptr %arrayidx36, align 4, !tbaa !3
  call void @llvm.lifetime.end.p0(i64 4, ptr %acc) #2
  br label %for.inc37

for.inc37:                                        ; preds = %for.end32
  %21 = load i32, ptr %x, align 4, !tbaa !3
  %inc38 = add nsw i32 %21, 1
  store i32 %inc38, ptr %x, align 4, !tbaa !3
  br label %for.cond1, !llvm.loop !10

for.end40:                                        ; preds = %for.cond.cleanup3
  br label %for.inc41

for.inc41:                                        ; preds = %for.end40
  %22 = load i32, ptr %y, align 4, !tbaa !3
  %inc42 = add nsw i32 %22, 1
  store i32 %inc42, ptr %y, align 4, !tbaa !3
  br label %for.cond, !llvm.loop !11

for.end44:                                        ; preds = %for.cond.cleanup
  ret void

unreachable:                                      ; preds = %cleanup26, %cleanup
  unreachable
}

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.start.p0(i64 immarg, ptr nocapture) #1

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.end.p0(i64 immarg, ptr nocapture) #1

; Function Attrs: nounwind
define dso_local void @conv_rt(i32 noundef %n) #0 {
entry:
  %n.addr = alloca i32, align 4
  %y = alloca i32, align 4
  %cleanup.dest.slot = alloca i32, align 4
  %x = alloca i32, align 4
  %acc = alloca i32, align 4
  %ky = alloca i32, align 4
  %iy = alloca i32, align 4
  store i32 %n, ptr %n.addr, align 4, !tbaa !3
  call void @llvm.lifetime.start.p0(i64 4, ptr %y) #2
  store i32 0, ptr %y, align 4, !tbaa !3
  br label %for.cond

for.cond:                                         ; preds = %for.inc24, %entry
  %0 = load i32, ptr %y, align 4, !tbaa !3
  %1 = load i32, ptr %n.addr, align 4, !tbaa !3
  %cmp = icmp slt i32 %0, %1
  br i1 %cmp, label %for.body, label %for.cond.cleanup

for.cond.cleanup:                                 ; preds = %for.cond
  store i32 2, ptr %cleanup.dest.slot, align 4
  call void @llvm.lifetime.end.p0(i64 4, ptr %y) #2
  br label %for.end27

for.body:                                         ; preds = %for.cond
  call void @llvm.lifetime.start.p0(i64 4, ptr %x) #2
  store i32 0, ptr %x, align 4, !tbaa !3
  br label %for.cond1

for.cond1:                                        ; preds = %for.inc20, %for.body
  %2 = load i32, ptr %x, align 4, !tbaa !3
  %cmp2 = icmp slt i32 %2, 16
  br i1 %cmp2, label %for.body4, label %for.cond.cleanup3

for.cond.cleanup3:                                ; preds = %for.cond1
  store i32 5, ptr %cleanup.dest.slot, align 4
  call void @llvm.lifetime.end.p0(i64 4, ptr %x) #2
  br label %for.end23

for.body4:                                        ; preds = %for.cond1
  call void @llvm.lifetime.start.p0(i64 4, ptr %acc) #2
  store i32 0, ptr %acc, align 4, !tbaa !3
  call void @llvm.lifetime.start.p0(i64 4, ptr %ky) #2
  store i32 0, ptr %ky, align 4, !tbaa !3
  br label %for.cond5

for.cond5:                                        ; preds = %for.inc, %for.body4
  %3 = load i32, ptr %ky, align 4, !tbaa !3
  %cmp6 = icmp slt i32 %3, 3
  br i1 %cmp6, label %for.body8, label %for.cond.cleanup7

for.cond.cleanup7:                                ; preds = %for.cond5
  store i32 8, ptr %cleanup.dest.slot, align 4
  call void @llvm.lifetime.end.p0(i64 4, ptr %ky) #2
  br label %for.end

for.body8:                                        ; preds = %for.cond5
  call void @llvm.lifetime.start.p0(i64 4, ptr %iy) #2
  %4 = load i32, ptr %y, align 4, !tbaa !3
  %5 = load i32, ptr %ky, align 4, !tbaa !3
  %add = add nsw i32 %4, %5
  %sub = sub nsw i32 %add, 1
  store i32 %sub, ptr %iy, align 4, !tbaa !3
  %6 = load i32, ptr %iy, align 4, !tbaa !3
  %cmp9 = icmp slt i32 %6, 0
  br i1 %cmp9, label %if.then, label %lor.lhs.false

lor.lhs.false:                                    ; preds = %for.body8
  %7 = load i32, ptr %iy, align 4, !tbaa !3
  %8 = load i32, ptr %n.addr, align 4, !tbaa !3
  %cmp10 = icmp sge i32 %7, %8
  br i1 %cmp10, label %if.then, label %if.end

if.then:                                          ; preds = %lor.lhs.false, %for.body8
  store i32 10, ptr %cleanup.dest.slot, align 4
  br label %cleanup

if.end:                                           ; preds = %lor.lhs.false
  %9 = load i32, ptr %iy, align 4, !tbaa !3
  %and = and i32 %9, 15
  %idxprom = sext i32 %and to i64
  %arrayidx = getelementptr inbounds [16 x [16 x i32]], ptr @img, i64 0, i64 %idxprom
  %10 = load i32, ptr %x, align 4, !tbaa !3
  %idxprom11 = sext i32 %10 to i64
  %arrayidx12 = getelementptr inbounds [16 x i32], ptr %arrayidx, i64 0, i64 %idxprom11
  %11 = load i32, ptr %arrayidx12, align 4, !tbaa !3
  %12 = load i32, ptr %acc, align 4, !tbaa !3
  %add13 = add nsw i32 %12, %11
  store i32 %add13, ptr %acc, align 4, !tbaa !3
  store i32 0, ptr %cleanup.dest.slot, align 4
  br label %cleanup

cleanup:                                          ; preds = %if.end, %if.then
  call void @llvm.lifetime.end.p0(i64 4, ptr %iy) #2
  %cleanup.dest = load i32, ptr %cleanup.dest.slot, align 4
  switch i32 %cleanup.dest, label %unreachable [
    i32 0, label %cleanup.cont
    i32 10, label %for.inc
  ]

cleanup.cont:                                     ; preds = %cleanup
  br label %for.inc

for.inc:                                          ; preds = %cleanup.cont, %cleanup
  %13 = load i32, ptr %ky, align 4, !tbaa !3
  %inc = add nsw i32 %13, 1
  store i32 %inc, ptr %ky, align 4, !tbaa !3
  br label %for.cond5, !llvm.loop !12

for.end:                                          ; preds = %for.cond.cleanup7
  %14 = load i32, ptr %acc, align 4, !tbaa !3
  %15 = load i32, ptr %y, align 4, !tbaa !3
  %and15 = and i32 %15, 15
  %idxprom16 = sext i32 %and15 to i64
  %arrayidx17 = getelementptr inbounds [16 x [16 x i32]], ptr @out, i64 0, i64 %idxprom16
  %16 = load i32, ptr %x, align 4, !tbaa !3
  %idxprom18 = sext i32 %16 to i64
  %arrayidx19 = getelementptr inbounds [16 x i32], ptr %arrayidx17, i64 0, i64 %idxprom18
  store i32 %14, ptr %arrayidx19, align 4, !tbaa !3
  call void @llvm.lifetime.end.p0(i64 4, ptr %acc) #2
  br label %for.inc20

for.inc20:                                        ; preds = %for.end
  %17 = load i32, ptr %x, align 4, !tbaa !3
  %inc21 = add nsw i32 %17, 1
  store i32 %inc21, ptr %x, align 4, !tbaa !3
  br label %for.cond1, !llvm.loop !13

for.end23:                                        ; preds = %for.cond.cleanup3
  br label %for.inc24

for.inc24:                                        ; preds = %for.end23
  %18 = load i32, ptr %y, align 4, !tbaa !3
  %inc25 = add nsw i32 %18, 1
  store i32 %inc25, ptr %y, align 4, !tbaa !3
  br label %for.cond, !llvm.loop !14

for.end27:                                        ; preds = %for.cond.cleanup
  ret void

unreachable:                                      ; preds = %cleanup
  unreachable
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
!7 = distinct !{!7, !8}
!8 = !{!"llvm.loop.mustprogress"}
!9 = distinct !{!9, !8}
!10 = distinct !{!10, !8}
!11 = distinct !{!11, !8}
!12 = distinct !{!12, !8}
!13 = distinct !{!13, !8}
!14 = distinct !{!14, !8}
