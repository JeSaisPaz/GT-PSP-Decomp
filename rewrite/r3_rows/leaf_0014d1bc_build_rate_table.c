/* GT PSP EBOOT 0x0014D1BC - build the per-gear rate and angle tables. */
#include "r3_rows.h"

u32 leaf_0014d1bc_build_rate_table(R3RateSourceA *source_a, R3RateSourceB *source_b,
                                   R3RateOutput *out)
{
  const float step = r3b_bitsf(0x3DD67750u);
  const float default_speed = r3b_bitsf(0x447A0000u);
  u32 count = source_a->count_10;
  u32 index;
  out->count_00 = count;
  for (index = 0u; index <= count; ++index)
  {
    u16 speed;
    u16 second;
    float speed_value;
    float value;
    if (index < 2u)
    {
      speed = 1000u;
      speed_value = default_speed;
    }
    else
    {
      speed = source_a->halfwords_36[7u + index];
      speed_value = gt_fpu_cvt_s_w((s32) speed);
    }
    out->speeds_04[index] = speed;
    value = gt_fpu_mul(speed_value, step);
    if (index == 0u)
      value = r3b_neg(value);
    out->ratios_2C[index] = gt_fpu_div(value, source_a->ratios_80[index]);
    if ((index == 0u) || (index == count))
      second = source_b->value_CC;
    else
      second = source_a->halfwords_36[index];
    out->speeds_18[index] = second;
    value = gt_fpu_mul(gt_fpu_cvt_s_w((s32) second), step);
    if (index == 0u)
      value = r3b_neg(value);
    out->ratios_54[index] = gt_fpu_div(value, source_a->ratios_80[index]);
  }

  return 1u;
}


