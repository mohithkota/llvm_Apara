// APARA C subset refusal (completion step 5, 2026-11-20): R17 integer to pointer
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: an integer converted to a pointer is not supported
int g[4]; int r;
int main(void){ int *p = (int *)64; r = (p != 0); return 0; }
