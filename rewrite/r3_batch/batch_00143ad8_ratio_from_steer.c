/* GT PSP EBOOT 0x00143AD8 - ratio from the car +0x534 value and steer-scaled sum, capped at 1. */
#include "r3_batch.h"

float batch_00143ad8_ratio_from_steer(R3CarHolder *self)
{
  R3CarPhysics *part = GT_LOAD_P(R3CarPhysics, self->car);
  float scale = gt_fpu_cvt_s_w((s32) part->half_58E);
  float sum = gt_fpu_add(part->value_57C, part->value_580);
  float k = r3b_bitsf(0x38DBC304u);
  float c = r3_hot_data_004eeea4;
  float product = gt_fpu_mul(gt_fpu_mul(sum, scale), k);
  float sum_with_c = gt_fpu_add(product, c);
  float denominator = gt_fpu_add(c, sum_with_c);
  float ratio = gt_fpu_div(part->throttle_534, gt_fpu_div(product, denominator));
  if (1.0f < ratio)
    ratio = 1.0f;
  return ratio;
}


