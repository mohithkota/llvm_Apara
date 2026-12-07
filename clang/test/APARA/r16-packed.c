// APARA C subset refusal (completion step 5, 2026-11-20): R16 packed
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: attribute `packed` changes layout or meaning and is not supported
struct __attribute__((packed)) s { char a; int b; } v; int main(void){ return v.b; }
