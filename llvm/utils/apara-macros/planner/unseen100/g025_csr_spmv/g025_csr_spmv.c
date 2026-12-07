/* Sparse matrix-vector products in CSR form: y = A x and z = A y for a 50x50 int16 matrix whose
   pattern comes from a formula. Checked against a dense copy of A built from the same formula
   and multiplied column by column. */
#include <stdint.h>

#define R 50
#define C 50
#define MAXNNZ 900

int16_t g_val[MAXNNZ];
int16_t g_col[MAXNNZ];
int16_t g_rowptr[R + 1];
int32_t g_x[C];
int32_t g_y[R];
int32_t g_z[R];
int16_t g_dense[R * C];
int32_t g_ry[R];
int32_t g_rz[R];
int32_t g_nnz;
int32_t g_checksum;

static int is_nz(int i, int j)
{
    return i == j || (i * 7 + j * 3) % 11 < 2;
}

static int16_t entry(int i, int j)
{
    int v = (i * 13 + j * 7) % 31 - 15;
    return (int16_t)(v == 0 ? 16 : v);
}

static void build_csr(void)
{
    int k = 0;
    for (int i = 0; i < R; i++) {
        g_rowptr[i] = (int16_t)k;
        for (int j = 0; j < C; j++) {
            if (is_nz(i, j)) {
                g_val[k] = entry(i, j);
                g_col[k] = (int16_t)j;
                k++;
            }
        }
    }
    g_rowptr[R] = (int16_t)k;
    g_nnz = k;
    for (int j = 0; j < C; j++)
        g_x[j] = (j * 29) % 41 - 20;
}

static void spmv(const int32_t *in, int32_t *out)
{
    for (int i = 0; i < R; i++) {
        int32_t s = 0;
        for (int k = g_rowptr[i]; k < g_rowptr[i + 1]; k++)
            s += g_val[k] * in[g_col[k]];
        out[i] = s;
    }
}

static void dense_mv(const int32_t *in, int32_t *out)
{
    for (int i = 0; i < R; i++)
        out[i] = 0;
    for (int j = 0; j < C; j++) {
        int32_t xj = in[j];
        const int16_t *col = &g_dense[j];
        for (int i = 0; i < R; i++)
            out[i] += col[i * C] * xj;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    build_csr();
    spmv(g_x, g_y);
    spmv(g_y, g_z);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            g_dense[i * C + j] = is_nz(i, j) ? entry(i, j) : 0;
    dense_mv(g_x, g_ry);
    dense_mv(g_ry, g_rz);
    int32_t cs = g_nnz;
    for (int i = 0; i < R; i++)
        cs += g_y[i] + g_z[i] / 8;
    g_checksum = cs;
    for (int i = 0; i < R; i++) {
        if (g_y[i] != g_ry[i])
            return 1;
        if (g_z[i] != g_rz[i])
            return 2;
    }
        /* KERNEL END */
return 0;
}
