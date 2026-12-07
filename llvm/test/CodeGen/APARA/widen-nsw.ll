; IPB step 3 (2026-11-21), -apara-widen-nsw (APARAWidenNSW.cpp): 32-bit nsw arithmetic whose value must be extended
; (a sign-extended address index, a signed compare, a sext) is computed in 64 bits -- no `$cast ($i32)` after it.
; Operands here are loads ($ld ($i32) sign-extends: free leaves). Unsigned (non-nsw) arithmetic keeps its wrap cast.
; (A 32-bit ARGUMENT leaf costs one cast at entry: the APARA ABI does not promise extended arguments.) A signed compare of widened values is (a - b) vs 0.
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t0
; RUN: FileCheck %s --check-prefix=OFF --input-file=%t0
; RUN: llc -march=apara -O2 -apara-widen-nsw %s -o /dev/null -apara-mcode=%t1
; RUN: FileCheck %s --check-prefix=ON --input-file=%t1
; OFF-LABEL: idx:
; OFF: $cast ($i64) $r{{[0-9]+}} ($i32)
; ON-LABEL: idx:
; ON-NOT: $cast
; ON-LABEL: wrap:
; ON: $cast ($i64) $r{{[0-9]+}} ($u32)
define i64 @idx(ptr %p, ptr %pa) {
  %a = load i32, ptr %pa
  %pb = getelementptr i32, ptr %pa, i64 1
  %b = load i32, ptr %pb
  %m = mul nsw i32 %a, %b
  %s = add nsw i32 %m, 3
  %e = sext i32 %s to i64
  %q = getelementptr i64, ptr %p, i64 %e
  %v = load i64, ptr %q
  ret i64 %v
}
define i64 @wrap(ptr %p, i32 %a, i32 %b) {
  %m = mul i32 %a, %b
  %e = zext i32 %m to i64
  %q = getelementptr i64, ptr %p, i64 %e
  %v = load i64, ptr %q
  ret i64 %v
}
