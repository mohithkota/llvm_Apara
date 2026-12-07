// APARA C subset refusal (completion step 5, 2026-11-20): R10 return address
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: unsupported C extension: GCC builtin `__builtin_return_address`
int main(void){ return __builtin_return_address(0) != 0; }
