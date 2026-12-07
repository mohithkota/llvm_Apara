/* A small stack-machine interpreter (switch on opcode) runs two int16 bytecode programs for several
   inputs: sum of squares 1..n and Fibonacci(n) mod 1000 (number of runs from a global).
   Checked against direct C loops computing the same functions. */
#include <stdint.h>

#define MAXRUN 40
#define PLEN 40
#define STK 16

enum { OP_HALT, OP_PUSH, OP_LOAD, OP_STORE, OP_ADD, OP_SUB, OP_MUL, OP_MOD, OP_DUP, OP_JNZ, OP_JMP, OP_POP };

int16_t g_prog[2][PLEN];
int32_t g_stack[STK];
int32_t g_reg[4];
int32_t g_out[2][MAXRUN];
int32_t g_steps[2][MAXRUN];
int g_runs;
int32_t g_checksum;

static void load_programs(void)
{
    int16_t *p = g_prog[0];
    int k = 0;
    /* r1 = 0; loop: r1 = r1 + r0*r0; r0 = r0 - 1; if r0 != 0 goto loop; push r1; halt */
    p[k++] = OP_PUSH; p[k++] = 0; p[k++] = OP_STORE; p[k++] = 1;
    /* loop at 4 */
    p[k++] = OP_LOAD; p[k++] = 1; p[k++] = OP_LOAD; p[k++] = 0; p[k++] = OP_DUP; p[k++] = OP_MUL;
    p[k++] = OP_ADD; p[k++] = OP_STORE; p[k++] = 1;
    p[k++] = OP_LOAD; p[k++] = 0; p[k++] = OP_PUSH; p[k++] = 1; p[k++] = OP_SUB; p[k++] = OP_DUP;
    p[k++] = OP_STORE; p[k++] = 0; p[k++] = OP_JNZ; p[k++] = 4;
    p[k++] = OP_LOAD; p[k++] = 1; p[k++] = OP_HALT;
    while (k < PLEN)
        p[k++] = OP_HALT;

    p = g_prog[1];
    k = 0;
    /* r1 = 0 (a), r2 = 1 (b); loop: t = (a + b) % 1000; a = b; b = t; r0--; jnz; push a */
    p[k++] = OP_PUSH; p[k++] = 0; p[k++] = OP_STORE; p[k++] = 1;
    p[k++] = OP_PUSH; p[k++] = 1; p[k++] = OP_STORE; p[k++] = 2;
    /* loop at 8 */
    p[k++] = OP_LOAD; p[k++] = 2; p[k++] = OP_DUP; p[k++] = OP_LOAD; p[k++] = 1; p[k++] = OP_ADD;
    p[k++] = OP_PUSH; p[k++] = 1000; p[k++] = OP_MOD; p[k++] = OP_STORE; p[k++] = 2;
    p[k++] = OP_STORE; p[k++] = 1;
    p[k++] = OP_LOAD; p[k++] = 0; p[k++] = OP_PUSH; p[k++] = 1; p[k++] = OP_SUB; p[k++] = OP_DUP;
    p[k++] = OP_STORE; p[k++] = 0; p[k++] = OP_JNZ; p[k++] = 8;
    p[k++] = OP_LOAD; p[k++] = 1; p[k++] = OP_HALT;
    while (k < PLEN)
        p[k++] = OP_HALT;
}

/* returns the value on top of the stack at HALT; *steps gets the executed instruction count */
static int32_t run(const int16_t *prog, int32_t input, int32_t *steps)
{
    int pc = 0, sp = 0;
    int32_t n = 0;
    for (int r = 0; r < 4; r++)
        g_reg[r] = 0;
    g_reg[0] = input;
    for (;;) {
        if (pc < 0 || pc >= PLEN || n > 5000)
            break;
        int op = prog[pc++];
        n++;
        int32_t a, b;
        switch (op) {
        case OP_PUSH:
            g_stack[sp++] = prog[pc++];
            break;
        case OP_LOAD:
            g_stack[sp++] = g_reg[prog[pc++] & 3];
            break;
        case OP_STORE:
            g_reg[prog[pc++] & 3] = g_stack[--sp];
            break;
        case OP_ADD:
            b = g_stack[--sp];
            a = g_stack[--sp];
            g_stack[sp++] = a + b;
            break;
        case OP_SUB:
            b = g_stack[--sp];
            a = g_stack[--sp];
            g_stack[sp++] = a - b;
            break;
        case OP_MUL:
            b = g_stack[--sp];
            a = g_stack[--sp];
            g_stack[sp++] = a * b;
            break;
        case OP_MOD:
            b = g_stack[--sp];
            a = g_stack[--sp];
            g_stack[sp++] = b != 0 ? a % b : 0;
            break;
        case OP_DUP:
            a = g_stack[sp - 1];
            g_stack[sp++] = a;
            break;
        case OP_JNZ:
            a = g_stack[--sp];
            if (a != 0)
                pc = prog[pc];
            else
                pc++;
            break;
        case OP_JMP:
            pc = prog[pc];
            break;
        case OP_POP:
            sp--;
            break;
        case OP_HALT:
        default:
            *steps = n;
            return sp > 0 ? g_stack[sp - 1] : -1;
        }
        if (sp < 0 || sp >= STK - 1)
            break;
    }
    *steps = n;
    return -2;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_runs = 30;
    load_programs();
    for (int r = 0; r < g_runs; r++) {
        int32_t n = 1 + (r * 7 + 3) % 37;
        g_out[0][r] = run(g_prog[0], n, &g_steps[0][r]);
        g_out[1][r] = run(g_prog[1], n, &g_steps[1][r]);
    }
    int32_t cs = 0;
    for (int r = 0; r < g_runs; r++)
        cs += g_out[0][r] + g_out[1][r] * 3 + g_steps[0][r] + g_steps[1][r];
    g_checksum = cs;

    int r = 0;
    while (r < g_runs) {
        int32_t n = 1 + (r * 7 + 3) % 37;
        int32_t sq = 0;
        for (int32_t k = n; k >= 1; k--)
            sq += k * k;
        int32_t a = 0, b = 1;
        for (int32_t k = 0; k < n; k++) {
            int32_t t = (a + b) % 1000;
            a = b;
            b = t;
        }
        if (g_out[0][r] != sq)
            return 1;
        if (g_out[1][r] != a)
            return 2;
        if (g_steps[0][r] != 2 + 12 * n + 2)
            return 3;
        if (g_steps[1][r] != 4 + 14 * n + 2)
            return 4;
        r++;
    }
        /* KERNEL END */
return 0;
}
