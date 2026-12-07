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
    uint16_t total = 0xFFFFu;
    for (int32_t b = 0; b < NBLK; b++) {
        uint16_t crc = 0xFFFFu;
        for (int32_t i = 0; i < BLK; i++) {
            uint8_t x = g_data[b * BLK + i];
            crc = (uint16_t)((crc << 8) ^ g_tab[((crc >> 8) ^ x) & 0xFFu]);
            total = (uint16_t)((total << 8) ^ g_tab[((total >> 8) ^ x) & 0xFFu]);
        }
        g_crc[b] = crc;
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
