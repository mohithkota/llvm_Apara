// R21 implicit function declaration: clang's C99 rule (completion step 5, 2026-11-20)
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: call to undeclared function 'foo'
int main(void){ return foo(); }
