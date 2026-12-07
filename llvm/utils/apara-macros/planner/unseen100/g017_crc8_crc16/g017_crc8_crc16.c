/* CRC-8 (poly 0x07) and CRC-16/CCITT (poly 0x1021, init 0xFFFF) of fixed-size uint8 messages,
   computed bit by bit, checked against table-driven versions whose tables are built at run time. */
#include <stdint.h>

#define NMSG 15
#define MLEN 40

uint8_t g_msg[NMSG * MLEN];
uint8_t g_crc8[NMSG];
uint16_t g_crc16[NMSG];
uint8_t g_t8[256];
uint16_t g_t16[256];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < NMSG * MLEN; i++)
        g_msg[i] = (uint8_t)((i * 167 + 13) ^ (i >> 5));
}

static void compute(void)
{
    for (int m = 0; m < NMSG; m++) {
        uint8_t c8 = 0;
        uint16_t c16 = 0xFFFF;
        for (int i = 0; i < MLEN; i++) {
            uint8_t b = g_msg[m * MLEN + i];
            c8 ^= b;
            c16 ^= (uint16_t)(b << 8);
            for (int k = 0; k < 8; k++) {
                if (c8 & 0x80)
                    c8 = (uint8_t)((c8 << 1) ^ 0x07);
                else
                    c8 = (uint8_t)(c8 << 1);
                if (c16 & 0x8000)
                    c16 = (uint16_t)((c16 << 1) ^ 0x1021);
                else
                    c16 = (uint16_t)(c16 << 1);
            }
        }
        g_crc8[m] = c8;
        g_crc16[m] = c16;
    }
}

static void build_tables(void)
{
    for (int v = 0; v < 256; v++) {
        uint32_t r8 = (uint32_t)v;
        uint32_t r16 = (uint32_t)v << 8;
        int k = 8;
        while (k-- > 0) {
            r8 = (r8 << 1) ^ ((r8 & 0x80u) ? 0x07u : 0u);
            r16 = (r16 << 1) ^ ((r16 & 0x8000u) ? 0x1021u : 0u);
        }
        g_t8[v] = (uint8_t)(r8 & 0xFFu);
        g_t16[v] = (uint16_t)(r16 & 0xFFFFu);
    }
}

static int check(void)
{
    build_tables();
    const uint8_t *p = g_msg;
    for (int m = 0; m < NMSG; m++) {
        uint32_t c8 = 0, c16 = 0xFFFFu;
        const uint8_t *end = p + MLEN;
        while (p < end) {
            c8 = g_t8[(c8 ^ *p) & 0xFFu];
            c16 = ((c16 << 8) & 0xFF00u) ^ g_t16[((c16 >> 8) ^ *p) & 0xFFu];
            p++;
        }
        if (c8 != g_crc8[m])
            return 1 + m;
        if (c16 != g_crc16[m])
            return 20 + m;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    compute();
    uint32_t cs = 0;
    for (int m = 0; m < NMSG; m++)
        cs = (cs << 3) ^ (cs >> 29) ^ ((uint32_t)g_crc16[m] << 8) ^ g_crc8[m];
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return check();
}
