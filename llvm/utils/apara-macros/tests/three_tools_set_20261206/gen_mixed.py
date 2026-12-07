#!/usr/bin/env python3
"""gen_mixed.py: 4 more designed MIXED programs (tool interactions), added 2026-12-06 after the owner asked whether one
mixed case is enough. Same rules as gen.py v1 (external inputs, KERNEL markers around the work only)."""
import os, json, random
D = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'progs'); R = random.Random(202612062)
def put(n, body, inp):
    open(os.path.join(D, n + '.c'), 'w').write('#include <stdint.h>\n' + body)
    json.dump(inp, open(os.path.join(D, n + '.inputs.json'), 'w'))
ri = lambda n, lo, hi: [R.randint(lo, hi) for _ in range(n)]
put('M2_mixed_lanes_vs_chain', '''
#define N 512
int16_t A[N];
int16_t B[N];
int16_t C[N]; int32_t g_sum; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  int32_t s = 0;
  for (int i = 0; i < N; i++) { int16_t v = (int16_t)(A[i] * 3 + B[i]); C[i] = v; s += v; }
  /* KERNEL END */
  g_sum = s; uint32_t t = 0; for (int i = 0; i < N; i++) t = t * 31u + (uint16_t)C[i]; g_cs = t ^ (uint32_t)s; return 0; }
''', {'A': ri(512, -3000, 3000), 'B': ri(512, -3000, 3000)})
put('M3_mixed_windows_branches', '''
#define RR 6
#define W 61
int16_t X[RR * W];
int16_t Y[W]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  for (int c = 0; c < W; c++) {
    int32_t s = 0; for (int r = 0; r < RR; r++) s += X[r * W + c];
    if (s > 2000) s = 2000; else if (s < -2000) s = -2000;
    Y[c] = (int16_t)s; }
  /* KERNEL END */
  uint32_t t = 0; for (int c = 0; c < W; c++) t = t * 31u + (uint16_t)Y[c]; g_cs = t; return 0; }
''', {'X': ri(6 * 61, -1000, 1000)})
put('M4_mixed_aligned_and_misaligned', '''
#define W 61
int16_t P[2 * W + 3];
int16_t Q[64];
int32_t Y[W]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  for (int c = 0; c < W; c++) Y[c] = P[W + c] * 5 + Q[c] - P[c];
  /* KERNEL END */
  uint32_t t = 0; for (int c = 0; c < W; c++) t = t * 31u + (uint32_t)Y[c]; g_cs = t; return 0; }
''', {'P': ri(2 * 61 + 3, -2000, 2000), 'Q': ri(64, -2000, 2000)})
put('M5_mixed_gather_feeds_sum', '''
#define N 512
uint8_t Bt[N];
uint64_t g_acc; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  uint64_t acc = 0;
  for (int k = 0; k < N / 8; k++) { uint64_t x = 0; for (int d = 0; d < 8; d++) x = x << 8 | Bt[8 * k + d]; acc += x >> 3; }
  /* KERNEL END */
  g_acc = acc; g_cs = (uint32_t)(acc ^ (acc >> 32)); return 0; }
''', {'Bt': ri(512, 0, 255)})
print('4 mixed programs')
