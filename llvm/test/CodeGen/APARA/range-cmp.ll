; RUN: llc -march=apara -O2 -apara-range-cmp -stop-after=codegenprepare %s -o - | FileCheck %s --check-prefix=ON
; RUN: llc -march=apara -O2 -stop-after=codegenprepare %s -o - | FileCheck %s --check-prefix=OFF
; Step 1 (-apara-range-cmp): a signed compare / smax of values proven to have >= 2 sign bits (here sign-extended i16,
; one of them arriving through a loop phi from another block) becomes (a - b) vs 0: a - b cannot overflow, so its
; sign is the answer (one operation instead of the overflow-safe chain). Full-range i64 arguments are left alone.
; ON-LABEL: @narrow
; ON: %apara.rc = sub nsw i64 %m, %x
; ON: icmp sgt i64 %apara.rc, 0
; ON: %apara.nn = sub nsw i64 %iv, %lim
; ON: icmp slt i64 %apara.nn, 0
; OFF-LABEL: @narrow
; OFF-NOT: apara.
; ON-LABEL: @wide
; ON-NOT: apara.
; ON: icmp sgt i64 %a, %b
define i64 @narrow(ptr %p, i16 %n) {
entry:
  %lim = sext i16 %n to i64
  br label %loop
loop:
  %i = phi i16 [ 0, %entry ], [ %i1, %loop ]
  %m = phi i64 [ -129, %entry ], [ %m1, %loop ]
  %pi = getelementptr inbounds i16, ptr %p, i16 %i
  %x16 = load i16, ptr %pi, align 2
  %x = sext i16 %x16 to i64
  %m1 = call i64 @llvm.smax.i64(i64 %m, i64 %x)
  %i1 = add i16 %i, 1
  %iv = sext i16 %i1 to i64
  %c = icmp sgt i64 %lim, %iv
  br i1 %c, label %loop, label %exit
exit:
  ret i64 %m1
}
define i1 @wide(i64 %a, i64 %b) {
  %c = icmp sgt i64 %a, %b
  ret i1 %c
}
declare i64 @llvm.smax.i64(i64, i64)
