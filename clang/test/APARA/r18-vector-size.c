// APARA C subset refusal (completion step 5, 2026-11-20): R18 vector_size
// RUN: not %clang_apara -fsyntax-only %s 2>&1 | FileCheck %s
// CHECK: error: REFUSED: attribute `vector_size` changes layout or meaning and is not supported
typedef int v4 __attribute__((vector_size(16))); v4 x; int main(void){ return 0; }
