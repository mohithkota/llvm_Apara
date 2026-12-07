#include <stdint.h>
#include <apara_c.h>
typedef unsigned long long U;
int16_t A[8][8], B[8][8]; int32_t C[8][8]; int64_t g_x;
int main(void) { for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) { A[i][j] = (int16_t)(i * 3 - j); B[i][j] = (int16_t)(j * 5 - i); } for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) { int32_t s = 0; for (int k = 0; k < 8; k++) s += A[i][k] * B[k][j]; C[i][j] = s; } U t = 0; for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) t = t * 31 + (uint32_t)C[i][j]; g_x = (int64_t)t; return 0; }
