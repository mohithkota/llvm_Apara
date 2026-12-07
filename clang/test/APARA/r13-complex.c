// APARA C subset refusal (completion step 5, 2026-11-20): R13 _Complex
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: datatype error: `_Complex int`: complex types are not supported
_Complex int z; int main(void){ return 0; }
