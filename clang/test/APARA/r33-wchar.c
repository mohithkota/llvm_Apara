// APARA C subset refusal (completion step 5, 2026-11-20): R33 wchar_t
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: datatype error: wide-character type `wchar_t` is not supported
#include <stddef.h>
wchar_t w; int main(void){ return 0; }
