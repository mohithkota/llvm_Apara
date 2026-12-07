; Q5: a diamond whose arms only compute values (no stores) is if-converted by LLVM's EarlyIfConversion into a
; `$cmov` (no branch); an arm with a store is not.
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t
; RUN: FileCheck %s --input-file=%t

@g = global i64 0

define i64 @diamond(i64 %a, i64 %b) {
; CHECK-LABEL: diamond:
; CHECK: $cmov ? ($i64)
; CHECK-NOT: $goto
; CHECK: $return
entry:
  %c = icmp sgt i64 %a, 0
  br i1 %c, label %t, label %f
t:
  %x = mul i64 %a, %b
  %x2 = add i64 %x, 3
  br label %j
f:
  %y = sub i64 %b, %a
  %y2 = xor i64 %y, 5
  br label %j
j:
  %r = phi i64 [ %x2, %t ], [ %y2, %f ]
  ret i64 %r
}

define void @store_arm(i64 %a) {
; CHECK-LABEL: store_arm:
; CHECK: $goto
entry:
  %c = icmp sgt i64 %a, 0
  br i1 %c, label %t, label %j
t:
  store i64 %a, ptr @g
  br label %j
j:
  ret void
}
