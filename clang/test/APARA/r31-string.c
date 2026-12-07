// APARA C subset refusal (completion step 5, 2026-11-20): R31 string literal
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: a string literal is not supported
const char *s = "hi"; int main(void){ return 0; }
