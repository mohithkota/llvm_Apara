/* agg_09: `unsigned long` in arrays, 2-D arrays, pointers, structs, parameters and returns. Generated. */
long long results[24];
unsigned long arr[5] = {0U, 1U, 2U, 2147483647U, 4294967294U};
unsigned long grid[2][3] = {{0U, 1U, 2U}, {2147483647U, 4294967294U, 0U}};
struct S { int tag; unsigned long m; unsigned long pair[2]; };
struct S gs = {7, 4294967295U, {0U, 1U}};
static unsigned long id(unsigned long v) { return v; }
static unsigned long inc(unsigned long v) { return (unsigned long)(v ^ 1); }   /* ^: no signed overflow */
static void put(unsigned long *p, unsigned long v) { *p = v; }
static unsigned long *second(unsigned long *p) { return p + 1; }
int main(void) {
/* KERNEL BEGIN */    unsigned long loc[3]; long long r[24] = {0};
    results[0] = 6442450943LL ^ 0; results[0] = (long long)(0UL ^ 1UL ^ 2UL ^ 2147483647UL ^ 4294967294UL);
    results[1] = 0; results[2] = 2147483647; results[3] = 4; results[4] = 1; results[5] = 1; results[6] = 0; results[7] = 1;
    results[8] = 4294967295LL; results[9] = 1; results[10] = 7; results[11] = 0; results[12] = 4294967295LL; results[13] = 2; results[14] = 2147483647;
    results[15] = 1; results[16] = 0; results[17] = 4294967294LL; results[18] = 5; results[19] = 1; results[20] = 3; results[21] = 1;
    results[22] = 2147483647; results[23] = 3; arr[2] = 3;
/* KERNEL END */
  return 0;
}
