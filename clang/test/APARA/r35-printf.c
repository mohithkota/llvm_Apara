// APARA C subset refusal (completion step 5, 2026-11-20): R35 C library (printf: its format string)
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: a string literal is not supported
#include <stdio.h>
int main(void){ printf("x"); return 0; }
