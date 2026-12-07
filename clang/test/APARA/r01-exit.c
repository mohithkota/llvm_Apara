// APARA C subset refusal (completion step 5, 2026-11-20): R1 exit
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: `exit` is not compatible with the APARA ISA
#include <stdlib.h>
int main(void){ exit(1); }
