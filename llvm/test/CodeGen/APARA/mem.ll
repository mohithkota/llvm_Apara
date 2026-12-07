; Load / store addressing (completion step 5, 2026-11-20): [reg + imm10] for a constant offset, [reg + reg] for a
; variable index (scaled by a shift), store width from the IR type.
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t
; RUN: FileCheck %s --input-file=%t
; CHECK-LABEL: mem:
; CHECK-DAG: << [[IX:\$r[0-9]+]] ($i64) $r3 3
; CHECK-DAG: $ld ($i64) $r{{[0-9]+}} [$r2 + 24]
; CHECK-DAG: $ld ($i64) $r{{[0-9]+}} [$r2 + [[IX]]]
; CHECK: $st ($i32) [$r4 + 20] $r{{[0-9]+}}
; CHECK: $return
define void @mem(ptr %p, i64 %i, ptr %q) {
  %a = getelementptr i64, ptr %p, i64 3
  %v = load i64, ptr %a
  %b = getelementptr i64, ptr %p, i64 %i
  %w = load i64, ptr %b
  %s = add i64 %v, %w
  %c = getelementptr i32, ptr %q, i64 5
  %t = trunc i64 %s to i32
  store i32 %t, ptr %c
  ret void
}
