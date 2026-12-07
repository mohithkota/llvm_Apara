    for (int32_t b = 0; b < NB; b++)
        g_hist[b] = 0;
    int64_t M35 = 35 * ((((int64_t)1 << 22) + width - 1) / width);
    int64_t K = ((int64_t)1 << 22) - (int64_t)lo * M35;
    uint8_t H[320];
    for (int32_t b = 0; b < 320; b++) H[b] = 0;
    for (int32_t i = 0; i < NPIX; i += 8) {
        ap_word w = ap_ld_be64(&g_px[i]);
        { int64_t q = ((int64_t)ap_slice(w, 63, 56) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          H[0 + q]++; }
        { int64_t q = ((int64_t)ap_slice(w, 55, 48) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          H[40 + q]++; }
        { int64_t q = ((int64_t)ap_slice(w, 47, 40) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          H[80 + q]++; }
        { int64_t q = ((int64_t)ap_slice(w, 39, 32) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          H[120 + q]++; }
        { int64_t q = ((int64_t)ap_slice(w, 31, 24) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          H[160 + q]++; }
        { int64_t q = ((int64_t)ap_slice(w, 23, 16) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          H[200 + q]++; }
        { int64_t q = ((int64_t)ap_slice(w, 15, 8) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          H[240 + q]++; }
        { int64_t q = ((int64_t)ap_slice(w, 7, 0) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          H[280 + q]++; }
    }
    for (int32_t b = 0; b < NB; b++)
        g_hist[b] = (uint16_t)(H[0+b]+H[40+b]+H[80+b]+H[120+b]+H[160+b]+H[200+b]+H[240+b]+H[280+b]);
    int32_t best = 0;
    for (int32_t b = 1; b < NB; b++)
        if (g_hist[b] > g_hist[best])
            best = b;
    g_maxbin = best;
