// APARA C subset refusal (completion step 5, 2026-11-20): R2 abort
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: `abort` is not compatible with the APARA ISA
#include <stdlib.h>
int main(void){ abort(); }
