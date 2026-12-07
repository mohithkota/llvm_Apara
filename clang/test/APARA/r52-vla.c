// APARA back-end refusal (completion step 5, 2026-11-20): R52 VLA of run-time size
// RUN: not %clang_apara -S %s -o %t.s 2>&1 | FileCheck %s
// CHECK: error: APARA: a variable-length array (dynamic stack allocation) is not supported
// CHECK-NOT: PLEASE submit a bug report
volatile int n = 3;
int f(void){ int a[n]; for (int i = 0; i < n; i++) a[i] = i; return a[n-1]; }
int r; int main(void){ r = f(); return 0; }
