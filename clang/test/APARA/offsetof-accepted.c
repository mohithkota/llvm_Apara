// offsetof is ACCEPTED on the LLVM path (owner 2026-11-20; production refuses it, R16, because of its slot model).
// The LLVM path lays structs out in C order with natural alignment (APARA data model: int 4, long 4, pointer 8,
// long long 8), the same layout every field access uses; probes against gcc (padding, nested, arrays) all PASS.
// RUN: %clang_apara -S -emit-llvm %s -o - | FileCheck %s
// CHECK: @r = {{.*}}global [6 x i32] [i32 8, i32 16, i32 20, i32 24, i32 32, i32 40]
#include <stddef.h>
struct s { int a; int *p; long l; char c; long long q; unsigned short u; };
int r[6] = {offsetof(struct s, p), offsetof(struct s, l), offsetof(struct s, c),
            offsetof(struct s, q), offsetof(struct s, u), sizeof(struct s)};
int main(void) { return 0; }
