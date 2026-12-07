/* 4-bit weight packing: int8 values in [-8,7] packed two per byte (low nibble first) and eight
   per uint32 word; then unpacked with sign extension and summed. Reference packs/unpacks
   nibble-by-nibble with a different indexing scheme. */
#include <stdint.h>

#define N 256

int8_t Val[N];
uint8_t Packed8[N / 2];
uint32_t Packed32[N / 8];
int8_t Unp[N];
uint8_t Packed8R[N / 2];
uint32_t Packed32R[N / 8];
int8_t UnpR[N];
int32_t g_checksum;

static void pack_unpack(void)
{
    for (int i = 0; i < N / 2; i++) {
        uint8_t lo = (uint8_t)(Val[2 * i] & 0x0F);
        uint8_t hi = (uint8_t)(Val[2 * i + 1] & 0x0F);
        Packed8[i] = (uint8_t)(lo | (hi << 4));
    }
    for (int w = 0; w < N / 8; w++) {
        uint32_t word = 0;
        for (int k = 7; k >= 0; k--)
            word = (word << 4) | (uint32_t)(Val[w * 8 + k] & 0x0F);
        Packed32[w] = word;
    }
    for (int i = 0; i < N / 2; i++) {
        int32_t lo = Packed8[i] & 0x0F;
        int32_t hi = Packed8[i] >> 4;
        Unp[2 * i] = (int8_t)(lo >= 8 ? lo - 16 : lo);
        Unp[2 * i + 1] = (int8_t)(hi >= 8 ? hi - 16 : hi);
    }
}

static void reference(void)
{
    for (int i = 0; i < N / 2; i++) Packed8R[i] = 0;
    for (int i = 0; i < N / 8; i++) Packed32R[i] = 0;
    int i = 0;
    while (i < N) {
        uint32_t nib = (uint32_t)(Val[i] + 16) % 16u;
        Packed8R[i / 2] = (uint8_t)(Packed8R[i / 2] + nib * ((i % 2) ? 16u : 1u));
        Packed32R[i / 8] += nib << (4 * (i % 8));
        i++;
    }
    for (int j = 0; j < N; j++) {
        uint32_t nib = (Packed32R[j / 8] >> (4 * (j % 8))) & 15u;
        int32_t v = (int32_t)(nib ^ 8u) - 8;   /* sign-extend a 4-bit value */
        UnpR[j] = (int8_t)v;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    for (int i = 0; i < N; i++)
        Val[i] = (int8_t)((i * 37 + 11) % 16 - 8);
    pack_unpack();
    reference();
    uint32_t cs = 0;
    for (int i = 0; i < N / 2; i++) {
        if (Packed8[i] != Packed8R[i]) return 1;
        cs = cs * 31u + Packed8[i];
    }
    for (int i = 0; i < N / 8; i++) {
        if (Packed32[i] != Packed32R[i]) return 2;
        cs = cs * 31u + Packed32[i];
    }
    int32_t sum = 0;
    for (int i = 0; i < N; i++) {
        if (Unp[i] != UnpR[i]) return 3;
        if (Unp[i] != Val[i]) return 4;
        sum += Unp[i] * (i % 5 + 1);
    }
    cs = cs * 31u + (uint32_t)sum;
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
