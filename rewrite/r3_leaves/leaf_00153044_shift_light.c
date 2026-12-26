/* GT PSP EBOOT 0x00153044 - shift light +0x1478 from gear band 0..3 and upshift side. */
#include "r3_leaves.h"

void leaf_00153044_shift_light(float rpm, R3CarSpec *spec, s32 gear)
{
  const u8 *bands = r3_hot_data_004da194;
  s32 clamped = (gear < 0) ? (0) : (gear);
  u32 band;
  u32 side;
  u32 entry;
  float low;
  float high;
  if (clamped > 3)
    clamped = 3;
  band = (u32) clamped;
  side = (0.0f < spec->value_26C) ? (1u) : (0u);
  entry = ((band * 2u) + side) * 2u;
  low = gt_fpu_cvt_s_w((s32) (bands[entry] * 10u));
  high = gt_fpu_cvt_s_w((s32) (bands[entry + 1] * 10u));
  if (rpm < low)
    spec->shift_light_1478 = 0.0f;
  else
    if (high <= rpm)
    spec->shift_light_1478 = 0.75f;
  else
    spec->shift_light_1478 = gt_fpu_add(gt_fpu_div(r3_mul(gt_fpu_sub(rpm, low), 0.5f), gt_fpu_sub(high, low)), 0.25f);
}

