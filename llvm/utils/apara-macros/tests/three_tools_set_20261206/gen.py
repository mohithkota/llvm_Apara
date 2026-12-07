#!/usr/bin/env python3
"""gen.py v1: 10 designed in/out programs for the three tools. Inputs are globals WITHOUT initialisers, values in
<prog>.inputs.json (v0 computed inputs from constants in main and LLVM pre-computed the work at compile time: L3 46
ticks for 512 multiply-adds). Plain C, integers only; KERNEL markers around the work only; checksum after."""
import os, json, random
D = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'progs'); R = random.Random(20261206)
def put(n, body, inp):
    open(os.path.join(D, n + '.c'), 'w').write('#include <stdint.h>\n' + body)
    json.dump(inp, open(os.path.join(D, n + '.inputs.json'), 'w'))
ri = lambda n, lo, hi: [R.randint(lo, hi) for _ in range(n)]
put('L1_lanes_elementwise_i16', '''
#define N 512
int16_t A[N];
int16_t B[N];
int16_t C[N]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  for (int i = 0; i < N; i++) C[i] = (int16_t)(A[i] + B[i] * 3 - (A[i] & B[i]));
  /* KERNEL END */
  uint32_t s = 0; for (int i = 0; i < N; i++) s = s * 31u + (uint16_t)C[i]; g_cs = s; return 0; }
''', {'A': ri(512, -9000, 9000), 'B': ri(512, -3000, 3000)})
put('L2_lanes_varshift_div', '''
#define N 400
int32_t A[N];
int32_t S[N];
int32_t R[N]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  for (int i = 0; i < N; i++) { int32_t s = S[i] & 15; R[i] = (A[i] >> s) / (int32_t)(1 + (s & 7)); }
  /* KERNEL END */
  uint32_t t = 0; for (int i = 0; i < N; i++) t = t * 31u + (uint32_t)R[i]; g_cs = t; return 0; }
''', {'A': ri(400, -1000000, 1000000), 'S': ri(400, 0, 1000)})
put('L3_lanes_dot_i8', '''
#define N 512
int8_t A[N];
int8_t B[N];
int32_t g_dot; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  int32_t s = 0; for (int i = 0; i < N; i++) s += A[i] * B[i];
  /* KERNEL END */
  g_dot = s; g_cs = (uint32_t)s * 2654435761u; return 0; }
''', {'A': ri(512, -128, 127), 'B': ri(512, -128, 127)})
put('W1_words_misaligned_rows', '''
#define RR 9
#define W 61
int16_t X[RR * W];
int32_t Y[W]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  for (int c = 0; c < W; c++) { int32_t s = 0; for (int r = 0; r < RR; r++) s += X[r * W + c]; Y[c] = s; }
  /* KERNEL END */
  uint32_t t = 0; for (int c = 0; c < W; c++) t = t * 31u + (uint32_t)Y[c]; g_cs = t; return 0; }
''', {'X': ri(9 * 61, -1000, 1000)})
put('W2_words_aligned_only', '''
#define RR 8
#define W 64
int16_t X[RR * W];
int32_t Y[W]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  for (int c = 0; c < W; c++) { int32_t s = 0; for (int r = 0; r < RR; r++) s += X[r * W + c]; Y[c] = s; }
  /* KERNEL END */
  uint32_t t = 0; for (int c = 0; c < W; c++) t = t * 31u + (uint32_t)Y[c]; g_cs = t; return 0; }
''', {'X': ri(8 * 64, -1000, 1000)})
put('W3_words_byte_gather_be', '''
#define N 512
uint8_t Bt[N];
uint64_t Wd[N / 8]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  for (int k = 0; k < N / 8; k++) { uint64_t x = 0; for (int d = 0; d < 8; d++) x = x << 8 | Bt[8 * k + d]; Wd[k] = x; }
  /* KERNEL END */
  uint32_t s = 0; for (int k = 0; k < N / 8; k++) s = s * 31u + (uint32_t)(Wd[k] >> 17); g_cs = s; return 0; }
''', {'Bt': ri(512, 0, 255)})
put('C1_chain_sum_i32', '''
#define N 1024
int32_t A[N];
int64_t g_sum; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  int64_t s = 0; for (int i = 0; i < N; i++) s += (int64_t)A[i] * (i & 7);
  /* KERNEL END */
  g_sum = s; g_cs = (uint32_t)(s ^ (s >> 32)); return 0; }
''', {'A': ri(1024, -2**30, 2**30)})
put('C2_chain_recurrence', '''
#define N 1024
uint32_t g_seed;
uint32_t Out[N]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  uint32_t x = g_seed; for (int i = 0; i < N; i++) { x = x * 1103515245u + 12345u; Out[i] = x >> 16; }
  /* KERNEL END */
  uint32_t s = 0; for (int i = 0; i < N; i++) s = s * 31u + Out[i]; g_cs = s; return 0; }
''', {'g_seed': 987654321})
put('C3_chain_max_count_branchy', '''
#define N 800
int16_t A[N];
int32_t g_max, g_cnt; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  int32_t mx = -32768, cnt = 0;
  for (int i = 0; i < N; i++) { int32_t v = A[i]; if (v > mx) mx = v; if (v > 5000) cnt++; else if (v < -5000) cnt += 2; }
  /* KERNEL END */
  g_max = mx; g_cnt = cnt; g_cs = (uint32_t)mx * 31u + (uint32_t)cnt; return 0; }
''', {'A': ri(800, -10000, 10000)})
put('X1_mixed_stencil_rows_sum', '''
#define RR 7
#define W 77
int16_t X[RR * W];
int16_t Y[(RR - 2) * W]; int64_t g_tot; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  int64_t tot = 0;
  for (int r = 1; r < RR - 1; r++) for (int c = 0; c < W; c++) {
    int16_t v = (int16_t)(X[(r - 1) * W + c] + 2 * X[r * W + c] + X[(r + 1) * W + c]); Y[(r - 1) * W + c] = v; tot += v; }
  /* KERNEL END */
  g_tot = tot; uint32_t s = 0; for (int i = 0; i < (RR - 2) * W; i++) s = s * 31u + (uint16_t)Y[i];
  g_cs = s ^ (uint32_t)tot; return 0; }
''', {'X': ri(7 * 77, -500, 500)})
print(len([f for f in os.listdir(D) if f.endswith('.c')]), 'designed programs')
