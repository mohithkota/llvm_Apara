// APARA C subset refusal (completion step 5, 2026-11-20): R11 inline asm
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: inline asm is not supported
int main(void){ __asm__("nop"); return 0; }
