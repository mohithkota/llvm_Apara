/* APARA PolyBench harness (llvm_frontend/polybench/convert.py) */
#define MINI_DATASET
#define DATA_TYPE_IS_INT
#define POLYBENCH_LOOP_BOUND(x, y) x
#define POLYBENCH_1D(var, d1, dd1) var[d1]
#define POLYBENCH_2D(var, d1, d2, dd1, dd2) var[d1][d2]
#define POLYBENCH_3D(var, d1, d2, d3, dd1, dd2, dd3) var[d1][d2][d3]
#define POLYBENCH_ARRAY(x) x
#define POLYBENCH_FREE_ARRAY(x)
#define polybench_start_instruments
#define polybench_stop_instruments
#define polybench_print_instruments
#define polybench_prevent_dce(func)
#define POLYBENCH_DUMP_TARGET 0
#define POLYBENCH_DUMP_START
#define POLYBENCH_DUMP_FINISH
#define POLYBENCH_DUMP_BEGIN(s)
#define POLYBENCH_DUMP_END(s)
#define fprintf(...) ((void)0)
/* PolyBench's integer mode defines none of these (its double mode: SCALAR_VAL(x) x, SQRT_FUN(x) sqrt(x), ...) */
#define SCALAR_VAL(x) x
#define SQRT_FUN(x) sqrt(x)
#define EXP_FUN(x) exp(x)
#define POW_FUN(x, y) pow(x, y)

/**
 * This version is stamped on May 10, 2016
 *
 * Contact:
 *   Louis-Noel Pouchet <pouchet.ohio-state.edu>
 *   Tomofumi Yuki <tomofumi.yuki.fr>
 *
 * Web address: http://polybench.sourceforge.net
 */
#ifndef _SYRK_H
# define _SYRK_H

/* Default to LARGE_DATASET. */
# if !defined(MINI_DATASET) && !defined(SMALL_DATASET) && !defined(MEDIUM_DATASET) && !defined(LARGE_DATASET) && !defined(EXTRALARGE_DATASET)
#  define LARGE_DATASET
# endif

# if !defined(M) && !defined(N)
/* Define sample dataset sizes. */
#  ifdef MINI_DATASET
#   define M 20
#   define N 30
#  endif

#  ifdef SMALL_DATASET
#   define M 60
#   define N 80
#  endif

#  ifdef MEDIUM_DATASET
#   define M 200
#   define N 240
#  endif

#  ifdef LARGE_DATASET
#   define M 1000
#   define N 1200
#  endif

#  ifdef EXTRALARGE_DATASET
#   define M 2000
#   define N 2600
#  endif


#endif /* !(M N) */

# define _PB_M POLYBENCH_LOOP_BOUND(M,m)
# define _PB_N POLYBENCH_LOOP_BOUND(N,n)


/* Default data type */
# if !defined(DATA_TYPE_IS_INT) && !defined(DATA_TYPE_IS_FLOAT) && !defined(DATA_TYPE_IS_DOUBLE)
#  define DATA_TYPE_IS_DOUBLE
# endif

#ifdef DATA_TYPE_IS_INT
#  define DATA_TYPE int
#  define DATA_PRINTF_MODIFIER "%d "
#endif

#ifdef DATA_TYPE_IS_FLOAT
#  define DATA_TYPE float
#  define DATA_PRINTF_MODIFIER "%0 "
#  define SCALAR_VAL(x) x##f
#  define SQRT_FUN(x) sqrtf(x)
#  define EXP_FUN(x) expf(x)
#  define POW_FUN(x,y) powf(x,y)
# endif

#ifdef DATA_TYPE_IS_DOUBLE
#  define DATA_TYPE double
#  define DATA_PRINTF_MODIFIER "%0.2lf "
#  define SCALAR_VAL(x) x
#  define SQRT_FUN(x) sqrt(x)
#  define EXP_FUN(x) exp(x)
#  define POW_FUN(x,y) pow(x,y)
# endif

#endif /* !_SYRK_H */

/**
 * This version is stamped on May 10, 2016
 *
 * Contact:
 *   Louis-Noel Pouchet <pouchet.ohio-state.edu>
 *   Tomofumi Yuki <tomofumi.yuki.fr>
 *
 * Web address: http://polybench.sourceforge.net
 */
/* syrk.c: this file is part of PolyBench/C */





/* Include polybench common header. */


/* Include benchmark-specific header. */



/* arrays at file scope (convert.py) */
#include <apara_c.h>
DATA_TYPE C[N][N];
DATA_TYPE A[N][M];

/* BASELINE NOTE: init_array and kernel_syrk inlined by hand into main (print_array is a no-op here). */
int main(int argc, char** argv)
{
/* KERNEL BEGIN */
  int n = N;
  int m = M;
  DATA_TYPE alpha;
  DATA_TYPE beta;
  int i, j, k;
  alpha = 1;
  beta = 1;
  for (i = 0; i < n; i++)
    for (j = 0; j < m; j++)
      A[i][j] = (DATA_TYPE) ((i*j+1)%n) / n;
  for (i = 0; i < n; i++)
    for (j = 0; j < n; j++)
      C[i][j] = (DATA_TYPE) ((i*j+2)%m) / m;
  for (i = 0; i < _PB_N; i++) {
    long long ra[10];
    _Pragma("clang loop unroll(full)")
    for (int w = 0; w < 10; w++) ra[w] = ap_ld_be64(&A[i][2*w]);
    for (j = 0; j + 1 <= i; j += 2) {
      long long s = 0, t = 0;
      _Pragma("clang loop unroll(full)")
      for (int w = 0; w < 10; w++) {
        s += (long long)ap_dot_vi32(ra[w], ap_ld_be64(&A[j][2*w]));
        t += (long long)ap_dot_vi32(ra[w], ap_ld_be64(&A[j+1][2*w]));
      }
      C[i][j] = C[i][j] * beta + (int)(alpha * (int)s);
      C[i][j+1] = C[i][j+1] * beta + (int)(alpha * (int)t);
    }
    for (; j <= i; j++) {
      long long s = 0;
      _Pragma("clang loop unroll(full)")
      for (int w = 0; w < 10; w++)
        s += (long long)ap_dot_vi32(ra[w], ap_ld_be64(&A[j][2*w]));
      C[i][j] = C[i][j] * beta + (int)(alpha * (int)s);
    }
  }
/* KERNEL END */
  return 0;
}

#undef fprintf
