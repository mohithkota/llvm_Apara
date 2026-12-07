# Rule A closeness (ruleA_20261205)

Ours = today's compiler (rescore.sh production flags), testdata set 1. Hand = SUMMARY.tsv set1.
correct = converted PASS and gcc golden values identical to the original (objects + return value).

| program | class | rewrites | orig | conv | golden | kernel ticks orig | kernel ticks conv | conv/orig | orig x hand | conv x hand | IPB orig | IPB conv | IPB hand |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| dm001_conv3x3_pad | ML | 33 | PASS | PASS | same | 2,879 | 22,870 | 7.944 | 24.19 | 192.18 | 2.70 | 1.72 | 7.77 |
| dm002_depthwise_conv | ML | 56 | PASS | PASS | same | 5,292 | 27,449 | 5.187 | 7.52 | 38.99 | 3.91 | 4.35 | 6.54 |
| dm006_attn_scores | ML | 37 | PASS | PASS | same | 12,650 | 38,180 | 3.018 | 14.69 | 44.34 | 2.39 | 4.62 | 7.02 |
| dm008_fir1d | ML | 22 | PASS | PASS | same | 30,405 | 50,109 | 1.648 | 43.37 | 71.48 | 4.56 | 4.89 | 7.58 |
| dm009_embed_bag | ML | 16 | PASS | PASS | same | 2,324 | 10,584 | 4.554 | 4.74 | 21.60 | 2.79 | 1.35 | 7.48 |
| h000_dense_rowmajor | ML | 19 | PASS | PASS | same | 969 | 4,810 | 4.964 | 8.01 | 39.75 | 3.63 | 1.67 | 6.74 |
| h010_gemm_i8_requant | ML | 52 | PASS | PASS | same | 3,471 | 16,471 | 4.745 | 7.92 | 37.61 | 6.37 | 3.87 | 7.37 |
| h037_avgpool_ceil_3x3s2 | ML | 61 | PASS | PASS | same | 1,722 | 2,466 | 1.432 | 22.96 | 32.88 | 1.85 | 1.62 | 6.75 |
| h047_lstm_cell_q7 | ML | 80 | PASS | PASS | same | 2,800 | 6,058 | 2.164 | 6.05 | 13.08 | 5.25 | 2.86 | 7.12 |
| h052_softmax_int | ML | 67 | PASS | PASS | same | 2,275 | 8,475 | 3.725 | 6.56 | 24.42 | 3.70 | 1.78 | 5.87 |
| dg001_hist_clamp | general | 29 | PASS | PASS | same | 13,053 | 20,002 | 1.532 | 13.08 | 20.04 | 1.51 | 1.17 | 6.60 |
| dg003_crc16_blocks | general | 42 | PASS | PASS | same | 3,138 | 7,534 | 2.401 | 6.20 | 14.89 | 2.71 | 2.59 | 5.80 |
| dg004_kmp_search | general | 31 | PASS | PASS | same | 13,482 | 15,050 | 1.116 | 18.91 | 21.11 | 1.19 | 1.11 | 5.54 |
| dg006_bsearch_keys | general | 27 | PASS | PASS | same | 31,408 | 38,620 | 1.230 | 14.16 | 17.41 | 1.21 | 1.29 | 7.31 |
| dg008_tokenizer | general | 57 | PASS | PASS | same | 16,297 | 16,064 | 0.986 | 7.77 | 7.66 | 1.38 | 1.44 | 4.78 |
| dg009_bit_ops | general | 82 | PASS | PASS | same | 3,652 | 13,752 | 3.766 | 3.34 | 12.57 | 6.89 | 2.58 | 5.59 |
| h064_sortnet8 | general | 22 | PASS | PASS | same | 629 | 3,832 | 6.092 | 1.18 | 7.18 | 6.82 | 1.81 | 7.22 |
| h086_edit_distance | general | 54 | PASS | PASS | same | 12,227 | 33,574 | 2.746 | 10.22 | 28.07 | 3.94 | 2.05 | 4.39 |
| h091_union_find | general | 42 | PASS | PASS | same | 1,804 | 2,525 | 1.400 | 3.91 | 5.48 | 1.33 | 1.43 | 5.07 |
| h092_bigint_mul | general | 30 | PASS | PASS | same | 2,528 | 13,216 | 5.228 | 33.26 | 173.89 | 3.25 | 1.56 | 7.08 |

| class | n | conv correct | geomean orig x hand | geomean conv x hand | median IPB orig | median IPB conv |
|---|---|---|---|---|---|---|
| ML | 10 | 10/10 | 11.22 | 38.96 | 3.67 | 2.32 |
| general | 10 | 10/10 | 7.84 | 17.01 | 2.11 | 1.50 |
