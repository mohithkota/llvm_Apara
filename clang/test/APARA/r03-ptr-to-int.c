// APARA C subset refusal (completion step 5, 2026-11-20): R3 pointer to integer (B29)
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: a pointer converted to an integer is not supported
int x; int main(void){ return (int)(long)&x; }
