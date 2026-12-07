// APARA C subset refusal (completion step 5, 2026-11-20): R14 __int128
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: datatype error: `__int128`: 128-bit integers are not supported
__int128 x; int main(void){ return 0; }
