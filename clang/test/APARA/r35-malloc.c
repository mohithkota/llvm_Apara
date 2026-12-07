// APARA back-end refusal (completion step 5, 2026-11-20): R35 malloc (no C library)
// RUN: not %clang_apara -S %s -o %t.s 2>&1 | FileCheck %s
// CHECK: error: APARA: call to `malloc`, which has no definition in this program
// CHECK-NOT: PLEASE submit a bug report
#include <stdlib.h>
int main(void){ int *p = malloc(4); return p != 0; }
