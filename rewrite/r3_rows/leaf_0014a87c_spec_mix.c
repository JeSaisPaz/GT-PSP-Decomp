/* GT PSP EBOOT 0x0014A87C - spec mix scaled by side/kind plus pair offset. */
#include "r3_rows.h"

float leaf_0014a87c_spec_mix(R3CarSpec *spec, s32 index, u32 flag, float x, float y)
{
  u32 side = ((u32) index) & 1u;
  s32 half = index >> 1;
  float value;
  if (index < 2)
  {
    float factor = (0.0f <= x) ? ((side == 0u) ? (spec->value_138) : (spec->value_13C)) : ((side == 0u) ? (spec->value_13C) : (spec->value_138));
    value = gt_fpu_mul(gt_fpu_mul(x, spec->value_1390), factor);
  }
  else
    if (spec->byte_146C == 1u)
  {
    float factor = (0.0f <= x) ? ((side == 0u) ? (spec->value_138) : (spec->value_13C)) : ((side == 0u) ? (spec->value_13C) : (spec->value_138));
    value = gt_fpu_mul(gt_fpu_mul(r3b_neg(x), spec->value_1468), factor);
  }
  else
    if ((spec->byte_146C == 5u) && ((flag & 0xFFu) != 0u))
  {
    float factor = (0.0f <= x) ? ((side == 0u) ? (spec->value_138) : (spec->value_13C)) : ((side == 0u) ? (spec->value_13C) : (spec->value_138));
    value = gt_fpu_mul(y, factor);
  }
  else
  {
    value = 0.0f;
  }
  if (side == 0u)
    value = gt_fpu_sub(value, spec->values_1398[half]);
  else
    value = gt_fpu_add(value, spec->values_1398[half]);
  return value;
}

