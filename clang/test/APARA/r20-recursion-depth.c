// R20: the proven call depth needs more than the 64-entry return-address stack (B9 option (b), 2026-11-20)
// RUN: not %clang_apara -S %s -o %t.s 2>&1 | FileCheck %s
// CHECK: error: the deepest call chain needs {{[0-9]+}} B of stack (budget {{[0-9]+}} B) and {{[0-9]+}} return-address entries (hardware RAS: 64)
// CHECK-NOT: PLEASE submit a bug report
int r;
int g[128];
int f(int n) { if (!n) return 0; int x = f(n - 1); g[n] = x; return x * 3 + 1; }   /* not a tail call */
int main(void) { r = f(100); return 0; }
