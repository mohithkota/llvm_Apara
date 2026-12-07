// APARA C subset refusal (completion step 5, 2026-11-20): R15 _Atomic
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: datatype error: `_Atomic` is not supported
_Atomic int x; int main(void){ return x; }
