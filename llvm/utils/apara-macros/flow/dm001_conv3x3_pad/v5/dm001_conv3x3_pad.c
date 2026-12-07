#include <apara_c.h>
/* 2-D 3x3 convolution with zero padding (same-size output) on a small int8 image,
   int8 kernel, int32 output; fixed sizes. */
#include <stdint.h>
/* 8-byte window of an image row starting at byte s (s a multiple of 4); bytes outside the row are 0 (= padding).
   Built only from ALIGNED loads: $ld $i64 (whole word), $ld $u32 (half), $pack 64/32 (window across two words). */
static inline ap_word win8(const int8_t *row, int s, int width) {
    if (s < 0) return ap_ld_be32(row);                                              /* bytes 0..3 -> lanes 4..7 */
    if (s + 8 > width) return (ap_word)((unsigned long long)ap_ld_be32(row + s) << 32); /* lanes 0..3 */
    if (s % 8 == 0) return ap_ld_be64(row + s);
    return ap_pack_64_32(ap_ld_be32(row + s), ap_ld_be32(row + s + 4));
}

#define H 13
#define W 16

int8_t g_img[H * W];
int8_t g_ker[9];

int32_t g_out[H * W];
int32_t g_ref[H][W];
int32_t g_checksum;

int main(void)
{
    /* KERNEL BEGIN */
    /* APARA-C v5 (v4 + first row plain $dot): tap words (packed once) x 8-byte row windows with $dot; borders = zero lanes / dropped rows.
       K[kr][L]: kernel row kr in lanes L-1..L+1 (big-endian lanes: lane 0 = most significant byte). */
    ap_word K[3][8];
    _Pragma("clang loop unroll(full)")
    for (int kr = 0; kr < 3; kr++) {
        unsigned long long t = (unsigned long long)(uint8_t)g_ker[kr * 3] << 16 |
                               (unsigned long long)(uint8_t)g_ker[kr * 3 + 1] << 8 | (uint8_t)g_ker[kr * 3 + 2];
        _Pragma("clang loop unroll(full)")
        for (int L = 2; L <= 5; L++) K[kr][L] = (ap_word)(t << (8 * (6 - L)));
    }
        _Pragma("clang loop unroll(full)")
    for (int s = -4; s < W; s += 4) {              /* column block: window starts at byte s, centres in lanes 2..5 */
        ap_word win[H];                              /* each row's window loaded ONCE, reused by 3 output rows x 4 pixels */
        _Pragma("clang loop unroll(full)")
        for (int w = 0; w < H; w++) win[w] = win8(&g_img[w * W], s, W);
        _Pragma("clang loop unroll(full)")
        for (int r = 0; r < H; r++)
            _Pragma("clang loop unroll(full)")
            for (int L = 2; L <= 5; L++) {
                int c = s + L;
                if (c < 0 || c >= W) continue;
                /* first kernel row: plain $dot (no zero accumulator to copy), then $dot $accumulate */
                int k0 = r == 0 ? 1 : 0, k1 = r == H - 1 ? 1 : 2;   /* kernel rows inside the image */
                ap_word acc = ap_dot_vi8(win[r + k0 - 1], K[k0][L]);
                _Pragma("clang loop unroll(full)")
                for (int kr = k0 + 1; kr <= k1; kr++)
                    acc = ap_dot_acc_vi8(acc, win[r + kr - 1], K[kr][L]);
                g_out[r * W + c] = (int32_t)acc;
            }
    }
    /* KERNEL END */

    /* reference: scatter each input pixel into the outputs it touches */
    for (int r = 0; r < H; r++)
        for (int c = 0; c < W; c++)
            g_ref[r][c] = 0;
    int p = 0;
    while (p < H * W) {
        int ir = p / W, ic = p % W;
        int32_t v = g_img[p];
        int t = 0;
        while (t < 9) {
            int orow = ir - (t / 3) + 1;
            int ocol = ic - (t % 3) + 1;
            if (orow >= 0 && orow < H && ocol >= 0 && ocol < W)
                g_ref[orow][ocol] += v * g_ker[t];
            t++;
        }
        p++;
    }

    uint32_t sum = 0;
    for (int r = 0; r < H; r++)
        for (int c = 0; c < W; c++) {
            if (g_out[r * W + c] != g_ref[r][c]) return 2;
            sum = sum * 33u + (uint32_t)g_ref[r][c];
        }
    g_checksum = (int32_t)sum;
    return 0;
}
