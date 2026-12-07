; B9: a call chain deeper than the 64-entry hardware return-address stack is refused (production's message);
; recursion of run-time depth is not.
; RUN: not llc -march=apara -O2 %S/Inputs/deep-chain.ll -o /dev/null -apara-mcode=%t.mc 2>&1 | FileCheck %s --check-prefix=DEEP
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t.rec
; DEEP: the deepest call chain needs {{[0-9]+}} B of stack (budget {{[0-9]+}} B) and {{[0-9]+}} return-address entries (hardware RAS: 64)

define i64 @rec(i64 %n) {
  %c = icmp slt i64 %n, 2
  br i1 %c, label %done, label %more
more:
  %m = sub i64 %n, 1
  %r = call i64 @rec(i64 %m)
  %s = add i64 %r, %n
  ret i64 %s
done:
  ret i64 %n
}

define i32 @main() {
  %v = call i64 @rec(i64 10)
  %t = trunc i64 %v to i32
  ret i32 %t
}
