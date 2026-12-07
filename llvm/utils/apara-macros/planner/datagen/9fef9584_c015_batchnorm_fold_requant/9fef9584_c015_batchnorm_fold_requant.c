// Batch-norm folded into per-channel multiplier and bias, applied to an NHWC int8 map (36 pixels, 12 channels)
// and requantised /256 with saturation. Reference applies the unfolded (x-mean)*m + beta*256 form.
#include <stdint.h>
#define PIX 36
#define CH 12
int8_t in[PIX * CH];
int16_t gamma_[CH];
int16_t beta_[CH];
int16_t mean_[CH];
uint16_t var_[CH];
int32_t fm[CH];
int32_t fb[CH];
int8_t out[PIX * CH];
int8_t ref[PIX * CH];
int32_t g_checksum;

int main(void) {
  /* KERNEL BEGIN */
  for (int i = 0; i < PIX * CH; i++) in[i] = (int8_t)((i * 59 + 17) % 255 - 127);
  for (int c = 0; c < CH; c++) {
    gamma_[c] = (int16_t)((c * 23) % 61 - 20);
    beta_[c] = (int16_t)((c * 17) % 51 - 25);
    mean_[c] = (int16_t)((c * 29) % 41 - 20);
    var_[c] = (uint16_t)(1 + (c * 13) % 30);
  }
  for (int c = 0; c < CH; c++) {
    fm[c] = gamma_[c] * 256 / (var_[c] + 1);
    fb[c] = beta_[c] * 256 - mean_[c] * fm[c];
  }
  for (int p = 0; p < PIX; p++)
    for (int c = 0; c < CH; c++) {
      int32_t v = (in[p * CH + c] * fm[c] + fb[c]) / 256;
      out[p * CH + c] = (int8_t)(v > 127 ? 127 : (v < -128 ? -128 : v));
    }
  for (int c = 0; c < CH; c++) {
    int32_t m = (int32_t)gamma_[c] * 256 / ((int32_t)var_[c] + 1);
    for (int p = 0; p < PIX; p++) {
      int32_t v = ((in[p * CH + c] - mean_[c]) * m + beta_[c] * 256) / 256;
      if (v > 127) v = 127;
      if (v < -128) v = -128;
      ref[p * CH + c] = (int8_t)v;
    }
  }
  /* compare */
  int bad = 0;
  uint32_t cs = 0;
  for (int i = 0; i < PIX * CH; i++) {
    if (out[i] != ref[i]) bad = 1;
    cs = cs * 31u + (uint32_t)out[i];
  }
  g_checksum = (int32_t)cs;
  /* KERNEL END */
  return bad ? 1 : 0;
}
