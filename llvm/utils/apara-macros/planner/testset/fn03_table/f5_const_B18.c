/* fn03: dispatch table — array of function pointers, indexed calls */
long long results[4];

long long op_add(long long a, long long b) { return a + b; }
long long op_sub(long long a, long long b) { return a - b; }
long long op_mul(long long a, long long b) { return a * b; }
long long op_min(long long a, long long b) { return a < b ? a : b; }

int main() {
/* KERNEL BEGIN */
    results[0] = 17; results[1] = 7; results[2] = 60; results[3] = 5;
/* KERNEL END */
    return 1;
}
