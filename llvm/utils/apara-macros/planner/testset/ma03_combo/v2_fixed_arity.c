/* ma03: the combined case — a VARIADIC function with 5 named params
   (named 5th goes on the stack BEFORE the variadic extras), plus
   >4-arg and variadic functions calling each other */
long long results[4];
long long add5(long long a, long long b, long long c, long long d, long long e) { return a + b + c + d + e; }
static long long s0(long long b1, long long b2, long long b3, long long b4) { return b1 + b2 + b3 + b4; }
static long long s1(long long b1, long long b2, long long b3, long long b4, long long x) { return b1 + b2 + b3 + b4 + x; }
static long long s3(long long b1, long long b2, long long b3, long long b4, long long x, long long y, long long z) { return b1 + b2 + b3 + b4 + x + y + z; }
int main() {
/* KERNEL BEGIN */
    results[0] = s0(1, 2, 3, 4);
    results[1] = s3(1, 2, 3, 4, 10LL, 20LL, 30LL);
    results[2] = add5(1, 2, 3, 4, s1(0, 0, 0, 0, 5LL) + 5LL);
    results[3] = s1(add5(1,1,1,1,1), 0, 0, 0, add5(2,2,2,2,2));
/* KERNEL END */
    return 1;
}
