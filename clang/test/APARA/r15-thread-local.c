// APARA C subset refusal (completion step 5, 2026-11-20): R15 _Thread_local
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: datatype error: `_Thread_local` is not supported
_Thread_local int x; int main(void){ return x; }
