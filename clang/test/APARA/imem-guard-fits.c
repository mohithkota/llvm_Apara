// R1 IMEM guard (2026-11-20): with a forced unroll threshold the loop unrolls past IMEM; clang recompiles at a
// guard level and the image fits (no error, no step-down to -O1). Default threshold: no guard needed.
// RUN: %clang_apara -S %s -o %t.s -mllvm -apara-unroll-threshold=100000 2>&1 | FileCheck %s --check-prefix=FORCED
// RUN: %clang_apara -S %s -o %t.s 2>&1 | FileCheck %s --check-prefix=DEFAULT --allow-empty
// FORCED: APARA image error: image does not fit IMEM
// FORCED: APARA imem guard: level {{[1-4]}} fits
// DEFAULT-NOT: APARA imem guard
int g[2000];
int a;
int main(void) {
  for (int i = 0; i < 2000; i++)
    g[i] = a * i + 7;
  return 0;
}
