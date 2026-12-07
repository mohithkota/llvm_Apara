// APARA C subset refusal (completion step 5, 2026-11-20): R32 bit-field
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: datatype error: bit-field `a` is not supported
struct s { int a : 3; } v; int main(void){ return v.a; }
