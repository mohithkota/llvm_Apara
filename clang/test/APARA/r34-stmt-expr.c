// APARA C subset refusal (completion step 5, 2026-11-20): R34 GNU statement expression
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: unsupported C extension: use of GNU statement expression extension
int main(void){ return ({ int a = 1; a; }); }
