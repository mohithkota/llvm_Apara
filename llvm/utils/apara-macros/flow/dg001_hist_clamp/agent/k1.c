    for (int32_t b = 0; b < NB; b++)
        g_hist[b] = 0;
    uint64_t M = ((1u << 22) + (uint32_t)width - 1) / (uint32_t)width;
    uint32_t span = (uint32_t)(hi - lo);
    for (int32_t i = 0; i < NPIX; i += 8) {
        ap_word w = ap_ld_be64(&g_px[i]);
        { uint32_t v = (uint32_t)ap_slice(w, 63, 56);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
        { uint32_t v = (uint32_t)ap_slice(w, 55, 48);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
        { uint32_t v = (uint32_t)ap_slice(w, 47, 40);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
        { uint32_t v = (uint32_t)ap_slice(w, 39, 32);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
        { uint32_t v = (uint32_t)ap_slice(w, 31, 24);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
        { uint32_t v = (uint32_t)ap_slice(w, 23, 16);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
        { uint32_t v = (uint32_t)ap_slice(w, 15, 8);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
        { uint32_t v = (uint32_t)ap_slice(w, 7, 0);
          uint32_t u = v - (uint32_t)lo;
          uint32_t q = (uint32_t)(((uint64_t)(u * 35u) * M) >> 22);
          uint32_t b = (u <= span) ? q + 1 : ((v < (uint32_t)lo) ? 0 : 36);
          g_hist[b]++; }
    }
    int32_t best = 0;
    for (int32_t b = 1; b < NB; b++)
        if (g_hist[b] > g_hist[best])
            best = b;
    g_maxbin = best;
