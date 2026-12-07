// APARA back-end refusal (completion step 5, 2026-11-20): R10 setjmp (no C library)
// RUN: not %clang_apara -S %s -o %t.s 2>&1 | FileCheck %s
// CHECK: error: APARA: call to `_setjmp`, which has no definition in this program
// CHECK-NOT: PLEASE submit a bug report
#include <setjmp.h>
jmp_buf j; int main(void){ return setjmp(j); }
