/* Actuated traffic-light simulation at a two-way intersection over STEPS ticks: six phases
   (NS green/yellow/all-red, EW green/yellow/all-red) in a switch, car arrivals by formula,
   one departure per tick on green. Checked by a second simulator that encodes the phase as
   (direction, sub-phase) and uses if/else chains. */
#include <stdint.h>

#define STEPS 2000
#define MIN_GREEN 8
#define MAX_GREEN 25
#define YELLOW 3
#define ALLRED 1

enum { NS_G, NS_Y, NS_R, EW_G, EW_Y, EW_R };

uint8_t g_log[STEPS];
uint8_t g_rlog[STEPS];
int32_t g_res[4];
int32_t g_rres[4];
int32_t g_checksum;

static int arrive_ns(int t)
{
    return ((t * 7 + 3) % 10) < 4;
}

static int arrive_ew(int t)
{
    return ((t * 11 + 5) % 13) < 3 + (t / 500) % 3;
}

static void simulate(void)
{
    int phase = NS_G, timer = 0;
    int qns = 0, qew = 0, dep = 0, maxq = 0;
    for (int t = 0; t < STEPS; t++) {
        qns += arrive_ns(t);
        qew += arrive_ew(t);
        int next = phase;
        switch (phase) {
        case NS_G:
            if (qns > 0) {
                qns--;
                dep++;
            }
            if (timer + 1 >= MIN_GREEN && qew > 0 && (qns == 0 || timer + 1 >= MAX_GREEN))
                next = NS_Y;
            break;
        case NS_Y:
            if (timer + 1 >= YELLOW)
                next = NS_R;
            break;
        case NS_R:
            if (timer + 1 >= ALLRED)
                next = EW_G;
            break;
        case EW_G:
            if (qew > 0) {
                qew--;
                dep++;
            }
            if (timer + 1 >= MIN_GREEN && qns > 0 && (qew == 0 || timer + 1 >= MAX_GREEN))
                next = EW_Y;
            break;
        case EW_Y:
            if (timer + 1 >= YELLOW)
                next = EW_R;
            break;
        case EW_R:
        default:
            if (timer + 1 >= ALLRED)
                next = NS_G;
            break;
        }
        g_log[t] = (uint8_t)phase;
        if (next != phase) {
            phase = next;
            timer = 0;
        } else {
            timer++;
        }
        if (qns + qew > maxq)
            maxq = qns + qew;
    }
    g_res[0] = qns;
    g_res[1] = qew;
    g_res[2] = dep;
    g_res[3] = maxq;
}

static void ref_simulate(void)
{
    int dir = 0, sub = 0, elapsed = 0; /* dir 0 = NS, 1 = EW; sub 0 green, 1 yellow, 2 all-red */
    int q[2] = {0, 0};
    int dep = 0, maxq = 0;
    int t = 0;
    while (t < STEPS) {
        q[0] += arrive_ns(t);
        q[1] += arrive_ew(t);
        g_rlog[t] = (uint8_t)(dir * 3 + sub);
        elapsed++;
        int change = 0;
        if (sub == 0) {
            int own = dir, other = 1 - dir;
            if (q[own] > 0) {
                q[own]--;
                dep++;
            }
            if (elapsed >= MIN_GREEN && q[other] > 0) {
                if (q[own] == 0 || elapsed >= MAX_GREEN)
                    change = 1;
            }
        } else if (sub == 1) {
            change = elapsed >= YELLOW;
        } else {
            change = elapsed >= ALLRED;
        }
        if (change) {
            elapsed = 0;
            if (sub == 2) {
                sub = 0;
                dir = 1 - dir;
            } else {
                sub++;
            }
        }
        int tot = q[0] + q[1];
        if (tot > maxq)
            maxq = tot;
        t++;
    }
    g_rres[0] = q[0];
    g_rres[1] = q[1];
    g_rres[2] = dep;
    g_rres[3] = maxq;
}

int main(void)
{
    /* KERNEL BEGIN */

    simulate();
    ref_simulate();
    int32_t cs = 0;
    for (int t = 0; t < STEPS; t++)
        cs += g_log[t] * (t % 17 + 1);
    for (int k = 0; k < 4; k++)
        cs = cs * 3 + g_res[k];
    g_checksum = cs;
    for (int t = 0; t < STEPS; t++)
        if (g_log[t] != g_rlog[t])
            return 1;
    for (int k = 0; k < 4; k++)
        if (g_res[k] != g_rres[k])
            return 2 + k;
        /* KERNEL END */
return 0;
}
