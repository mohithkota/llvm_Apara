// APARA C subset refusal (completion step 5, 2026-11-20): R30 floating point
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: datatype error: `double`: floating-point types are not supported
double d; int main(void){ return 0; }
