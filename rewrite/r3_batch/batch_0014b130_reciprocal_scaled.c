/* GT PSP EBOOT 0x0014B130 - 1 / ((float)(s32)value * 0.278). */
#include "r3_batch.h"

float batch_0014b130_reciprocal_scaled(u32 value)
{
  float scaled = gt_fpu_mul(gt_fpu_cvt_s_w((s32) value), r3b_bitsf(0x3E8E38E4u));
  return gt_fpu_div(1.0f, scaled);
}


