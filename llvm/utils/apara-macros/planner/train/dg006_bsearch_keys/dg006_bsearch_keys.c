/* Binary search of g_nk input uint16 keys in a sorted input table of g_tn entries; result is the
   index if found, else -(insertion point) - 1; checked against a linear scan. */
#include <stdint.h>

#define MAXT 256
#define MAXK 300

uint16_t g_tab[MAXT];
int32_t g_tn;
uint16_t g_key[MAXK];
int32_t g_nk;

int16_t g_idx[MAXK];
int32_t g_found;
int16_t g_ridx[MAXK];
int32_t g_checksum;

int main(void)
{
    int32_t tn = g_tn;
    int32_t nk = g_nk;
    if (tn < 0)
        tn = 0;
    if (tn > MAXT)
        tn = MAXT;
    if (nk < 0)
        nk = 0;
    if (nk > MAXK)
        nk = MAXK;

/* KERNEL BEGIN */
    int32_t found = 0;
    for (int32_t k = 0; k < nk; k++) {
        uint16_t key = g_key[k];
        int32_t lo = 0;
        int32_t hi = tn - 1;
        int32_t res = -1;
        while (lo <= hi) {
            int32_t mid = lo + ((hi - lo) >> 1);
            uint16_t t = g_tab[mid];
            if (t == key) {
                res = mid;
                break;
            }
            if (t < key)
                lo = mid + 1;
            else
                hi = mid - 1;
        }
        if (res >= 0) {
            g_idx[k] = (int16_t)res;
            found++;
        } else {
            g_idx[k] = (int16_t)(-lo - 1);
        }
    }
    g_found = found;
/* KERNEL END */

    /* reference: linear scan for the first entry not below the key, keys taken from the end */
    int32_t rfound = 0;
    int32_t k = nk;
    while (k > 0) {
        k--;
        uint16_t want = g_key[k];
        int32_t i = 0;
        while (i < tn && g_tab[i] < want)
            i++;
        if (i < tn && want == g_tab[i]) {
            g_ridx[k] = (int16_t)i;
            rfound++;
        } else {
            g_ridx[k] = (int16_t)(-1 - i);
        }
    }

    if (rfound != g_found)
        return 1;
    uint32_t cs = (uint32_t)rfound;
    for (int32_t j = 0; j < nk; j++) {
        if (g_idx[j] != g_ridx[j])
            return 2;
        cs = cs * 263u + (uint32_t)(uint16_t)g_idx[j];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    return 0;
}
