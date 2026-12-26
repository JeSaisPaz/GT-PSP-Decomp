/* GT PSP EBOOT 0x0015ada0 - spec floats +0x13d0/+0x13d4 over 19.6 stored to out. */
#include "r3_leaves.h"

void leaf_0015ada0_scaled_pair_13d0(R3CarSpec *self, float *out)
{
  const float divisor = r3_bits_f32(0x419CCCCDu);
  out[0] = gt_fpu_div(self->value_13D0, divisor);
  out[1] = gt_fpu_div(self->value_13D4, divisor);
}

