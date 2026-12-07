; RUN: opt -mtriple=apara -passes='loop(loop-unroll-and-jam)' -apara-unroll-and-jam -apara-unroll-and-jam-trace -S %s -o /dev/null 2>&1 | FileCheck %s
; L5 (APARATargetTransformInfo.h): unroll-and-jam only under the APARA rules -- register cap, no memory chain between
; copies, no divide in the inner loop (one divider).
; CHECK-DAG: apara-ujam ok outer=outer percopy={{[0-9]+}} shared={{[0-9]+}} cap={{[0-9]+}}{{$}}
; CHECK-DAG: apara-ujam div outer=outer {{.*}}(divides)
define void @ok(ptr noalias %c, ptr noalias %a, ptr noalias %b) {
entry:
  br label %outer
outer:
  %i = phi i64 [ 0, %entry ], [ %i1, %latch ]
  br label %inner
inner:
  %k = phi i64 [ 0, %outer ], [ %k1, %inner ]
  %s = phi i64 [ 0, %outer ], [ %s1, %inner ]
  %pa = getelementptr i64, ptr %a, i64 %k
  %va = load i64, ptr %pa
  %row = mul i64 %k, 64
  %ib = add i64 %row, %i
  %pb = getelementptr i64, ptr %b, i64 %ib
  %vb = load i64, ptr %pb
  %m = mul i64 %va, %vb
  %s1 = add i64 %s, %m
  %k1 = add i64 %k, 1
  %kc = icmp ult i64 %k1, 64
  br i1 %kc, label %inner, label %latch
latch:
  %pc = getelementptr i64, ptr %c, i64 %i
  store i64 %s1, ptr %pc
  %i1 = add i64 %i, 1
  %ic = icmp ult i64 %i1, 64
  br i1 %ic, label %outer, label %exit
exit:
  ret void
}
define void @div(ptr noalias %c, ptr noalias %a) {
entry:
  br label %outer
outer:
  %i = phi i64 [ 0, %entry ], [ %i1, %latch ]
  br label %inner
inner:
  %k = phi i64 [ 0, %outer ], [ %k1, %inner ]
  %s = phi i64 [ 0, %outer ], [ %s1, %inner ]
  %pa = getelementptr i64, ptr %a, i64 %k
  %va = load i64, ptr %pa
  %d = sdiv i64 %va, 7
  %s1 = add i64 %s, %d
  %k1 = add i64 %k, 1
  %kc = icmp ult i64 %k1, 64
  br i1 %kc, label %inner, label %latch
latch:
  %pc = getelementptr i64, ptr %c, i64 %i
  store i64 %s1, ptr %pc
  %i1 = add i64 %i, 1
  %ic = icmp ult i64 %i1, 64
  br i1 %ic, label %outer, label %exit
exit:
  ret void
}
