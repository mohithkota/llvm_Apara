; Instruction selection and the .mcode text of the scalar ALU (C4.4, 2026-11-18).
; RUN: llc -march=apara -O2 %s -o /dev/null -apara-mcode=%t
; RUN: FileCheck %s --input-file=%t

define i64 @alu(i64 %a, i64 %b) {
; CHECK-LABEL: alu:
; CHECK-DAG: + $r{{[0-9]+}} ($i64) $r{{[0-9]+}} $r{{[0-9]+}}
; CHECK-DAG: * $r{{[0-9]+}} ($i64) $r{{[0-9]+}} $r{{[0-9]+}}
; CHECK-DAG: ^ $r{{[0-9]+}} ($i64) $r{{[0-9]+}} $r{{[0-9]+}}
; CHECK-DAG: >> $r{{[0-9]+}} ($u64) $r{{[0-9]+}} 3
; CHECK: $return
  %s = add i64 %a, %b
  %m = mul i64 %s, %a
  %x = xor i64 %m, %b
  %r = lshr i64 %x, 3
  ret i64 %r
}

define i64 @imm(i64 %a) {
; CHECK-LABEL: imm:
; CHECK: + $r{{[0-9]+}} ($i64) $r{{[0-9]+}} -5
  %r = add i64 %a, -5
  ret i64 %r
}

define i64 @sel(i64 %a, i64 %b, i64 %c) {
; CHECK-LABEL: sel:
; CHECK: $cmov ? ($i64)
  %t = icmp sgt i64 %a, 0
  %r = select i1 %t, i64 %b, i64 %c
  ret i64 %r
}
