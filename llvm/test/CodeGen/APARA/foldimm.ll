; item 1 (2026-11-19): imm10 constants are folded into & ^ * uses late (PeepholeOptimizer::foldImmediate), after
; MachineCombiner / MachineCSE; no `+ r $r0 imm` stays for a constant whose every use took the immediate.
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t
; RUN: FileCheck %s --input-file=%t
; RUN: llc -march=apara -O2 -apara-fold-imm=false %s -o /dev/null -apara-mcode=%t.off
; RUN: FileCheck %s --check-prefix=OFF --input-file=%t.off
; CHECK-LABEL: f:
; CHECK-NOT: + $r{{[0-9]+}} ($i64) $r0 5
; CHECK-DAG: & $r{{[0-9]+}} ($i64) $r{{[0-9]+}} 5
; CHECK-DAG: ^ $r{{[0-9]+}} ($i64) $r{{[0-9]+}} 5
; CHECK-DAG: * $r{{[0-9]+}} ($i64) $r{{[0-9]+}} 5
; OFF-LABEL: f:
; OFF: + $r{{[0-9]+}} ($i64) $r0 5
define i64 @f(i64 %a, i64 %b, i64 %c) {
  %x = and i64 %a, 5
  %y = xor i64 %b, 5
  %z = mul i64 %c, 5
  %s = add i64 %x, %y
  %t = add i64 %s, %z
  ret i64 %t
}
