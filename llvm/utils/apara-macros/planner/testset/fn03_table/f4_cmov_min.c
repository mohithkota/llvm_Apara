#include <apara_c.h>
/* fn03: dispatch table — array of function pointers, indexed calls */
long long results[4];

long long op_add(long long a, long long b) { return a + b; }
long long op_sub(long long a, long long b) { return a - b; }
long long op_mul(long long a, long long b) { return a * b; }
long long op_min(long long a, long long b) { return a < b ? a : b; }

int main() {
/* KERNEL BEGIN */
    long long a = 12, b = 5;
    results[0] = a + b; results[1] = a - b; results[2] = a * b; results[3] = ap_cmov_lt_i64(a - b, a, b);
/* KERNEL END */
    return 1;
}
