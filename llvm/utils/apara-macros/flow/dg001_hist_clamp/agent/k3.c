    for (int32_t b = 0; b < NB; b++)
        g_hist[b] = 0;
    int64_t lo64 = lo, width64 = width;
    int64_t M35 = 35 * ((((int64_t)1 << 22) + width - 1) / width);
    uint16_t h0[40];
    uint16_t h1[40];
    uint16_t h2[40];
    uint16_t h3[40];
    uint16_t h4[40];
    uint16_t h5[40];
    uint16_t h6[40];
    uint16_t h7[40];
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
    for (int32_t i = 0; i < NPIX; i += 8) {
        ap_word w = ap_ld_be64(&g_px[i]);
        { int64_t d = (int64_t)ap_slice(w, 63, 56) - lo64;
          int64_t d2 = ap_cmov_gt_i64(d - width64, width64, d);
          int64_t b = (d2 * M35 + 4194304) >> 22;
          b = ap_cmov_lt_i64(d, 0, b);
          h0[b]++; }
        { int64_t d = (int64_t)ap_slice(w, 55, 48) - lo64;
          int64_t d2 = ap_cmov_gt_i64(d - width64, width64, d);
          int64_t b = (d2 * M35 + 4194304) >> 22;
          b = ap_cmov_lt_i64(d, 0, b);
          h1[b]++; }
        { int64_t d = (int64_t)ap_slice(w, 47, 40) - lo64;
          int64_t d2 = ap_cmov_gt_i64(d - width64, width64, d);
          int64_t b = (d2 * M35 + 4194304) >> 22;
          b = ap_cmov_lt_i64(d, 0, b);
          h2[b]++; }
        { int64_t d = (int64_t)ap_slice(w, 39, 32) - lo64;
          int64_t d2 = ap_cmov_gt_i64(d - width64, width64, d);
          int64_t b = (d2 * M35 + 4194304) >> 22;
          b = ap_cmov_lt_i64(d, 0, b);
          h3[b]++; }
        { int64_t d = (int64_t)ap_slice(w, 31, 24) - lo64;
          int64_t d2 = ap_cmov_gt_i64(d - width64, width64, d);
          int64_t b = (d2 * M35 + 4194304) >> 22;
          b = ap_cmov_lt_i64(d, 0, b);
          h4[b]++; }
        { int64_t d = (int64_t)ap_slice(w, 23, 16) - lo64;
          int64_t d2 = ap_cmov_gt_i64(d - width64, width64, d);
          int64_t b = (d2 * M35 + 4194304) >> 22;
          b = ap_cmov_lt_i64(d, 0, b);
          h5[b]++; }
        { int64_t d = (int64_t)ap_slice(w, 15, 8) - lo64;
          int64_t d2 = ap_cmov_gt_i64(d - width64, width64, d);
          int64_t b = (d2 * M35 + 4194304) >> 22;
          b = ap_cmov_lt_i64(d, 0, b);
          h6[b]++; }
        { int64_t d = (int64_t)ap_slice(w, 7, 0) - lo64;
          int64_t d2 = ap_cmov_gt_i64(d - width64, width64, d);
          int64_t b = (d2 * M35 + 4194304) >> 22;
          b = ap_cmov_lt_i64(d, 0, b);
          h7[b]++; }
    }
    for (int32_t b = 0; b < NB; b++)
        g_hist[b] = (uint16_t)(h0[b]+h1[b]+h2[b]+h3[b]+h4[b]+h5[b]+h6[b]+h7[b]);
    int32_t best = 0;
    for (int32_t b = 1; b < NB; b++)
        if (g_hist[b] > g_hist[best])
            best = b;
    g_maxbin = best;
