// APARA C subset refusal (completion step 5, 2026-11-20): R4 relational compare of pointers (B31)
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: a relational comparison (`<`) of pointers that are not provably into the same object
int a, b; int main(void){ return &a < &b; }
