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
/* KERNEL BEGIN */
    unsigned long *p = arr; unsigned long *q = &arr[4]; struct S ls = gs; struct S *ps = &ls; unsigned long loc[3]; int i; long long s = 0;
    _Pragma("clang loop unroll(full)") for (i = 0; i < 5; i++) s ^= arr[i];          /* ^=: no signed overflow */
    results[0] = s; results[1] = *p; results[2] = *(p + 3); results[3] = q - p; results[4] = p < q;
    results[5] = *second(arr); results[6] = grid[1][2]; results[7] = grid[0][1] + 0;
    results[8] = ls.m; results[9] = ps->pair[1]; results[10] = ps->tag;
    ps->m = id(arr[0]); results[11] = ls.m; results[12] = inc(arr[4]);
    put(&loc[1], arr[2]); results[13] = loc[1]; loc[0] = arr[3]; loc[2] = loc[0]; results[14] = loc[2];
    p++; results[15] = *p; results[16] = p[-1]; results[17] = (q - 1)[1];
    results[18] = sizeof(arr) / sizeof(arr[0]); results[19] = sizeof(struct S) >= sizeof(unsigned long);
    arr[2] = (unsigned long)(arr[2] ^ arr[1]); results[20] = arr[2]; results[21] = id(inc(arr[0]));
    results[22] = *&grid[1][0]; results[23] = (&arr[4] - &arr[1]);
    /* KERNEL END */
  return 0;
}
