; B9 (fix 2026-11-21): global data ending at or above the stack top (0x7FF8) would share memory with the stack;
; the program is refused (the unsigned budget StackTop - GlobalsEnd used to wrap and let it through).
; RUN: not llc -march=apara -O2 %s -o /dev/null 2>&1 | FileCheck %s
; CHECK: APARA: the global data ends at byte {{[0-9]+}}, at or above the stack top (32760)
@big = global [40000 x i8] zeroinitializer
define i32 @main() {
  %p = getelementptr [40000 x i8], ptr @big, i64 0, i64 39999
  store i8 1, ptr %p
  ret i32 0
}
