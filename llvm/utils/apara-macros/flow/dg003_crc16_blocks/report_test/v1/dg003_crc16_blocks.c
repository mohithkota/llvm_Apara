#include <apara_c.h>
/* CRC-16-CCITT (poly 0x1021, init 0xFFFF) of 14 blocks of 37 input bytes plus the whole buffer,
   table-driven with the table built at run time; checked against a bitwise CRC. */
#include <stdint.h>

#define BLK 37
#define NBLK 14
#define NBYTES (BLK * NBLK)

uint8_t g_data[NBYTES];

uint16_t g_tab[256];
uint16_t g_crc[NBLK];
uint16_t g_total;
uint16_t g_ref[NBLK];
int32_t g_checksum;

static uint16_t crc_bitwise(uint16_t crc, uint8_t b)
{
    crc = (uint16_t)(crc ^ ((uint16_t)b << 8));
    int32_t k = 8;
    while (k-- > 0) {
        if (crc & 0x8000u)
            crc = (uint16_t)((crc << 1) ^ 0x1021u);
        else
            crc = (uint16_t)(crc << 1);
    }
    return crc;
}

int main(void)
{
    for (int32_t i = 0; i < 256; i++) {
        uint16_t c = (uint16_t)(i << 8);
        for (int32_t k = 0; k < 8; k++)
            c = (c & 0x8000u) ? (uint16_t)((c << 1) ^ 0x1021u) : (uint16_t)(c << 1);
        g_tab[i] = c;
    }

/* KERNEL BEGIN */
    uint16_t t1[256], t2[256], t3[256];
    for (int32_t i = 0; i < 256; i++) {
        uint16_t a = g_tab[i];
        uint16_t b1 = (uint16_t)((a << 8) ^ g_tab[a >> 8]);
        uint16_t b2 = (uint16_t)((b1 << 8) ^ g_tab[b1 >> 8]);
        uint16_t b3 = (uint16_t)((b2 << 8) ^ g_tab[b2 >> 8]);
        t1[i] = b1; t2[i] = b2; t3[i] = b3;
    }
    uint16_t c[NBLK];
    for (int32_t b = 0; b < NBLK; b++) c[b] = 0xFFFFu;
    for (int32_t i = 0; i < BLK; i++) {
        _Pragma("clang loop unroll(full)")
        for (int32_t b = 0; b < NBLK; b++) {
            uint8_t x = g_data[b * BLK + i];
            c[b] = (uint16_t)((c[b] << 8) ^ g_tab[((c[b] >> 8) ^ x) & 0xFFu]);
        }
    }
    for (int32_t b = 0; b < NBLK; b++) g_crc[b] = c[b];
    uint32_t s = 0xFFFFu;
    for (int32_t j = 0; j < NBYTES / 4; j++) {
        uint32_t m = (uint32_t)ap_ld_be32(&g_data[4 * j]);
        uint32_t x0 = (uint32_t)ap_slice(m, 31, 24);
        uint32_t x1 = (uint32_t)ap_slice(m, 23, 16);
        uint32_t x2 = (uint32_t)ap_slice(m, 15, 8);
        uint32_t x3 = (uint32_t)ap_slice(m, 7, 0);
        uint32_t pre = (uint32_t)t1[x2] ^ (uint32_t)g_tab[x3];
        s = (uint32_t)t3[(s >> 8) ^ x0] ^ (uint32_t)t2[(s & 0xFFu) ^ x1] ^ pre;
    }
    uint16_t total = (uint16_t)s;
    for (int32_t i = NBYTES & ~3; i < NBYTES; i++) {
        uint8_t x = g_data[i];
        total = (uint16_t)((total << 8) ^ g_tab[((total >> 8) ^ x) & 0xFFu]);
    }
    g_total = total;
/* KERNEL END */

    uint16_t rtotal = 0xFFFFu;
    const uint8_t *p = g_data;
    for (int32_t b = 0; b < NBLK; b++) {
        uint16_t c = 0xFFFFu;
        const uint8_t *end = p + BLK;
        while (p != end) {
            c = crc_bitwise(c, *p);
            rtotal = crc_bitwise(rtotal, *p);
            p++;
        }
        g_ref[b] = c;
    }

    uint32_t cs = 0;
    for (int32_t b = 0; b < NBLK; b++) {
        if (g_crc[b] != g_ref[b])
            return 1;
        cs = cs * 65599u + g_crc[b];
    }
    if (g_total != rtotal)
        return 2;
    cs ^= g_total;
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    return 0;
}
