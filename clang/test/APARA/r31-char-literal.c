// APARA C subset refusal (completion step 5, 2026-11-20): R31 character literal
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: datatype error: character literals are not supported
int main(void){ return 'a'; }
