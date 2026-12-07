// APARA C subset refusal (completion step 5, 2026-11-20): R34 typeof
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: unsupported C extension: extension keyword `typeof`
int x; int main(void){ typeof(x) y = 0; return y; }
