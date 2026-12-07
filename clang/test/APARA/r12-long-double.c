// APARA C subset refusal (completion step 5, 2026-11-20): R12 long double
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: datatype error: `long double`: floating-point types are not supported
long double x; int main(void){ return 0; }
