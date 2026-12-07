    for (int32_t b = 0; b < NB; b++)
        g_hist[b] = 0;
    int64_t M35 = 35 * ((((int64_t)1 << 22) + width - 1) / width);
    int64_t K = ((int64_t)1 << 22) - (int64_t)lo * M35;
    uint8_t lut[256];
    uint8_t h0[40];
    uint8_t h1[40];
    uint8_t h2[40];
    uint8_t h3[40];
    uint8_t h4[40];
    uint8_t h5[40];
    uint8_t h6[40];
    uint8_t h7[40];
    _Pragma("clang loop unroll_count(8)")
    for (int32_t v = 0; v < 256; v++) {
        int64_t q = (v * M35 + K) >> 22;
        q = ap_cmov_gt_i64(q - 36, 36, q);
        q = ap_cmov_lt_i64(q, 0, q);
        lut[v] = (uint8_t)q;
    }
    for (int32_t b = 0; b < 40; b++) {
        h0[b] = 0;
        h1[b] = 0;
        h2[b] = 0;
        h3[b] = 0;
        h4[b] = 0;
        h5[b] = 0;
        h6[b] = 0;
        h7[b] = 0;
    }
    _Pragma("clang loop unroll_count(4)")
    for (int32_t i = 0; i < NPIX; i += 8) {
        ap_word w = ap_ld_be64(&g_px[i]);
        h0[lut[ap_slice(w, 63, 56)]]++;
        h1[lut[ap_slice(w, 55, 48)]]++;
        h2[lut[ap_slice(w, 47, 40)]]++;
        h3[lut[ap_slice(w, 39, 32)]]++;
        h4[lut[ap_slice(w, 31, 24)]]++;
        h5[lut[ap_slice(w, 23, 16)]]++;
        h6[lut[ap_slice(w, 15, 8)]]++;
        h7[lut[ap_slice(w, 7, 0)]]++;
    }
    for (int32_t b = 0; b < NB; b++)
        g_hist[b] = (uint16_t)(h0[b]+h1[b]+h2[b]+h3[b]+h4[b]+h5[b]+h6[b]+h7[b]);
    int32_t best = 0;
    for (int32_t b = 1; b < NB; b++)
        if (g_hist[b] > g_hist[best])
            best = b;
    g_maxbin = best;
